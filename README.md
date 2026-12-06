# ESP32 AI Desk Buddy (Prototype)

A proof-of-concept Wi-Fi desktop companion prototype powered by an ESP32. It hosts a local web dashboard accessible from any phone or computer on the network (`buddy.local`), letting you chat with an AI assistant and view live local weather on a 16x2 LCD screen.

## Key Features
* **Local Web Chat Dashboard:** Serves a lightweight web interface directly from the ESP32 so you can send prompts from a phone browser.
* **Zero-Config Networking (mDNS):** Accessible via `http://buddy.local` without needing to look up dynamic IP addresses.
* **Live Weather Integration:** Fetches real-time local temperature and weather updates via external APIs.
* **Smart LCD Text Formatting:** Wraps responses cleanly across a 16x2 character grid so words don't get cut off mid-line.

## Hardware Used
* ESP32 Development Board
* 16x2 Character LCD Display (with I2C Backpack)
* Breadboard & Jumper Wires
* USB Power Supply

## Build Notes & Process
* **Status:** Functional Breadboard Proof-of-Concept.
* **My Role:** Hardware wiring, I2C display setup, mDNS/network testing, API debugging, and full-stack system integration.
* **Code:** Firmware and embedded HTML/CSS dashboard written with AI assistance and iterated on physical hardware.

## Future Improvements (v2)
* Move off the breadboard onto a soldered perfboard inside a 3D-printed desk enclosure.
* Add physical buttons or a rotary encoder to switch between weather, clock, and AI chat modes without needing a phone.
* Add Over-The-Air (OTA) updates for wireless firmware flashing.
