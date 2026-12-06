# ESP32 AI Desk Buddy (Prototype)

A proof-of-concept Wi-Fi desktop companion prototype powered by an ESP32 and the Gemini API. It hosts a local web dashboard accessible from any phone or computer on the network (`buddy.local`), letting you send prompts from a browser and read AI responses directly on a 16x2 LCD screen.

## Key Features
* **Local Web Chat Dashboard:** Serves a lightweight web interface directly from the ESP32 so you can chat from a phone or PC browser.
* **Zero-Config Networking (mDNS):** Accessible via `http://buddy.local` without needing to look up dynamic IP addresses.
* **Gemini API Integration:** Sends HTTPS API requests directly from the ESP32 (configured for `gemini-3.1-flash-lite` for fast, low-overhead replies) and parses JSON responses in real time.
* **Smart LCD Text Formatting:** Wraps AI replies cleanly across a 16x2 character grid so words don't get cut off mid-line.

## Hardware Used
* ESP32 Development Board
* 16x2 Character LCD Display (with I2C Backpack)
* Breadboard & Jumper Wires
* USB Power Supply

## Build Notes & Process
* **Status:** Functional Breadboard Proof-of-Concept.
* **My Role:** Core ESP32 firmware architecture, Wi-Fi/mDNS setup, HTTPS Gemini API integration, JSON parsing, LCD text-wrapping logic, and hardware wiring.
* **Tools Used:** AI was used as a development tool to generate the frontend HTML/CSS web dashboard and assist with debugging.

## Future Improvements (v2)
* Move off the breadboard onto a soldered perfboard inside a 3D-printed desk enclosure.
* Add physical buttons or a rotary encoder to scroll through longer AI responses on the LCD.
* Add Over-The-Air (OTA) updates for wireless firmware flashing.
