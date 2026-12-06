#include <WiFi.h>
#include <HTTPClient.h>
#include <BitBang_LiquidCrystal_I2C.h>

// put your wifi and api key here
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* apiKey = "YOUR_GEMINI_API_KEY";

const char* modelName = "gemini-3.1-flash-lite-preview";

// lcd screen setup (address 0x27, 16x2, sda 21, scl 22)
LiquidCrystal_I2C lcd(0x27, 16, 2, 21, 22);

// custom pixel shapes for the robot eyes
byte topLeft[8] = {0x03, 0x07, 0x0F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F};
byte topRight[8] = {0x18, 0x1C, 0x1E, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F};
byte botLeft[8] = {0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x0F, 0x07, 0x03};
byte botRight[8] = {0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1E, 0x1C, 0x18};
byte fullBlock[8] = {0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F};
byte angryInner[8] = {0x00, 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x1F};
byte happyArch[8] = {0x1F, 0x1F, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00};
byte blinkLine[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0x1F};

unsigned long lastAnimTime = 0;
int animStep = 0;

void putTile(int col, int row, byte tileIndex) {
  lcd.setCursor(col, row);
  lcd.write(tileIndex);
}

void drawNeutral(int offset) {
  lcd.clear();
  int L = 3 + offset;
  int R = 10 + offset;
  putTile(L, 0, 0); putTile(L + 1, 0, 4); putTile(L + 2, 0, 1);
  putTile(L, 1, 2); putTile(L + 1, 1, 4); putTile(L + 2, 1, 3);
  putTile(R, 0, 0); putTile(R + 1, 0, 4); putTile(R + 2, 0, 1);
  putTile(R, 1, 2); putTile(R + 1, 1, 4); putTile(R + 2, 1, 3);
}

void drawBlink() {
  lcd.clear();
  for (int c = 3; c <= 5; c++) { putTile(c, 0, 7); }
  for (int c = 10; c <= 12; c++) { putTile(c, 0, 7); }
}

void drawHappy() {
  lcd.clear();
  putTile(3, 0, 0); putTile(4, 0, 4); putTile(5, 0, 1);
  putTile(3, 1, 2); putTile(4, 1, 6); putTile(5, 1, 3);
  putTile(10, 0, 0); putTile(11, 0, 4); putTile(12, 0, 1);
  putTile(10, 1, 2); putTile(11, 1, 6); putTile(12, 1, 3);
}

// handles blinking and looking around while waiting
void updateIdleEyes() {
  unsigned long now = millis();
  if (animStep == 0 && now - lastAnimTime > 2000) {
    drawBlink(); lastAnimTime = now; animStep = 1;
  } else if (animStep == 1 && now - lastAnimTime > 120) {
    drawNeutral(0); lastAnimTime = now; animStep = 2;
  } else if (animStep == 2 && now - lastAnimTime > 1500) {
    drawHappy(); lastAnimTime = now; animStep = 3;
  } else if (animStep == 3 && now - lastAnimTime > 1500) {
    drawNeutral(-1); lastAnimTime = now; animStep = 4;
  } else if (animStep == 4 && now - lastAnimTime > 800) {
    drawNeutral(1); lastAnimTime = now; animStep = 5;
  } else if (animStep == 5 && now - lastAnimTime > 800) {
    drawNeutral(0); lastAnimTime = now; animStep = 0;
  }
}

// splits text across the 2 lcd lines
void showMessageOnLCD(String text) {
  text.replace("\n", " ");
  text.replace("\r", "");
  text.trim();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(text.substring(0, min((int)text.length(), 16)));

  if (text.length() > 16) {
    lcd.setCursor(0, 1);
    lcd.print(text.substring(16, min((int)text.length(), 32)));
  }
}

// pulls the actual reply text out of gemini's json response
String extractGeminiText(String json) {
  int keyIndex = json.indexOf("\"text\"");
  if (keyIndex == -1) {
    int errIndex = json.indexOf("\"message\"");
    if (errIndex != -1) {
      int s = json.indexOf("\"", errIndex + 9) + 1;
      int e = json.indexOf("\"", s);
      return json.substring(s, e);
    }
    return "No text found";
  }

  int colonIndex = json.indexOf(":", keyIndex);
  int startQuote = json.indexOf("\"", colonIndex) + 1;
  int endQuote = startQuote;

  while (endQuote < (int)json.length()) {
    endQuote = json.indexOf("\"", endQuote);
    if (endQuote == -1) break;
    if (json.charAt(endQuote - 1) != '\\') break;
    endQuote++;
  }

  String result = json.substring(startQuote, endQuote);
  result.replace("\\\"", "\"");
  result.replace("\\n", " ");
  return result;
}

// sends the prompt to gemini and gets the reply
String askGemini(String prompt) {
  if (WiFi.status() != WL_CONNECTED) {
    return "No WiFi!";
  }

  prompt.replace("\\", "\\\\");
  prompt.replace("\"", "\\\"");

  HTTPClient https;

  String url = "https://generativelanguage.googleapis.com/v1beta/models/" +
               String(modelName) + ":generateContent?key=" + String(apiKey);

  if (!https.begin(url)) {
    return "Conn failed";
  }

  https.addHeader("Content-Type", "application/json");
  https.setTimeout(15000);

  String requestBody =
    "{\"systemInstruction\":{\"parts\":[{\"text\":\"You are a cute tiny desk robot buddy. Reply in plain text ONLY, strictly 32 characters or less so it fits on a 16x2 LCD screen. No emojis.\"}]},"
    "\"contents\":[{\"parts\":[{\"text\":\"" + prompt + "\"}]}],"
    "\"generationConfig\":{\"maxOutputTokens\":128}}";

  int httpCode = https.POST(requestBody);
  String reply = "API Error " + String(httpCode);

  if (httpCode > 0) {
    String payload = https.getString();
    Serial.println("Raw API response: " + payload);
    reply = extractGeminiText(payload);
  } else {
    Serial.println("HTTP failed: " + https.errorToString(httpCode));
  }

  https.end();
  return reply;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  lcd.begin();
  lcd.backlight();

  lcd.createChar(0, topLeft);
  lcd.createChar(1, topRight);
  lcd.createChar(2, botLeft);
  lcd.createChar(3, botRight);
  lcd.createChar(4, fullBlock);
  lcd.createChar(5, angryInner);
  lcd.createChar(6, happyArch);
  lcd.createChar(7, blinkLine);

  showMessageOnLCD("Connecting WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  Serial.println("\nConnected! Type a message for your AI buddy:");
  showMessageOnLCD("Buddy Ready!");
  delay(1200);
  drawNeutral(0);
}

void loop() {
  updateIdleEyes();

  if (Serial.available() > 0) {
    String userInput = Serial.readStringUntil('\n');
    userInput.trim();

    if (userInput.length() > 0) {
      Serial.println("You: " + userInput);
      showMessageOnLCD("Thinking...");

      String aiResponse = askGemini(userInput);
      Serial.println("Buddy: " + aiResponse);

      showMessageOnLCD(aiResponse);
      delay(5000);

      drawNeutral(0);
      lastAnimTime = millis();
      animStep = 0;
    }
  }

  delay(20);
}
