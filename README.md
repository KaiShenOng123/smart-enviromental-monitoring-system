# Smart Environmental Monitoring System
#### Video Demo:  <URL https://youtu.be/t1067QTWn1I>
#### Description:

Hardware Components
- ESP32 microcontroller
- DHT22 temperature & humidity sensor
- Photoresistor (LDR) for ambient light
- LED
- Passive buzzer

Software
- ESP32 Firmware: C++ (Arduino framework)
- Backend: Flask, Flask-SocketIO, Flask-CORS
- Frontend: HTML, CSS, JavaScript

Features
1. Real-time Monitoring
- Temperature, humidity and light levels displayed on web dashboard
- Real-time updates via WebSocket
2. Automatic Mode
- LED automatically turns on when ambient light is low
- Buzzer sounds when temperature exceeds threshold (default 34.5°C)
3. Manual Mode
- Remotely control LED and buzzer from webpage
- Overrides automatic mode when activated
4. Adjustable Thresholds
- Change temperature and light thresholds via web interface
- No need to reflash ESP32

How It Works
1. ESP32 reads sensors every 2 seconds
2. Data sent to Flask server via HTTP POST
3. Flask processes data and returns control commands
4. ESP32 executes commands (LED on/off, buzzer on/off)
5. WebSocket pushes real-time updates to web dashboard

This project presents a fully functional Internet of Things system for real-time environmental monitoring and automated actuator control. The system is built around an ESP32 microcontroller, a DHT22 sensor, an LDR (light dependent resistor), an LED, a passive buzzer, and a Flask-based web server. It collects temperature, humidity, and ambient light data, displays them on a live dashboard, and controls the LED and buzzer both automatically (based on user-defined thresholds) and manually via the web interface.

The hardware architecture faced several physical constraints. Only half of a breadboard was available, which limited the usable ESP32 pins to one side of the board. Consequently, the originally planned BH1750 digital light sensor was abandoned because it required pins that were already occupied on the half breadboard. Instead, a simple LDR (photoresistor) was used as a replacement for ambient light sensing. This change saved two pins and reduced wiring complexity, although it required a voltage divider circuit and manual mapping of analog readings to light levels. The LDR was connected to GPIO 39, one of the pins that works reliably with WiFi enabled. The DHT22 was connected to GPIO 12 for one-wire temperature and humidity reading. The LED was driven by GPIO 32 and the passive buzzer by GPIO 27. All components shared a common ground and were powered from the ESP32's 5V pin.

The firmware on the ESP32 is written in C++ using the Arduino framework. It uses the DHT sensor library, WiFi library, HTTPClient, and ArduinoJson. The main loop reads sensors every two seconds and stores the latest values. A sendData() function runs every three seconds, constructing a JSON document containing temperature, humidity, and raw LDR analog value. It posts this data to the Flask endpoint /api/data. The ESP32 then waits for the server's response, which contains the desired LED and buzzer states. The firmware immediately applies these states using digitalWrite for the LED and tone() for the passive buzzer. No local control logic is stored on the ESP32; it acts purely as a sensor reader and command executor.

The Flask backend is written in Python. The /api/data endpoint receives sensor data, updates the global system state, and returns a JSON response containing the current LED and buzzer commands. The automatic control logic lives here: if auto_mode is true, the LED command is set to true when the LDR raw value exceeds 3500 (indicating darkness), and the buzzer command is set to true when temperature exceeds the user-defined threshold. The /api/mode endpoint allows the web frontend to switch between auto and manual modes and directly set LED or buzzer states in manual mode. The /api/thresholds endpoint changes thresholds without reflashing the ESP32. All state changes are immediately reflected in JSON responses and pushed to web clients via WebSocket.

The web frontend is a single HTML page using vanilla JavaScript. It opens a WebSocket connection to receive real-time sensor updates. The page shows three large cards for temperature, humidity and light. It has a checkbox for auto mode, two buttons for manual control, and two number inputs for thresholds. When a user clicks a manual button, the page first disables auto mode then sends a POST request to /api/mode with the desired actuator state.

Testing confirmed all functions. In auto mode, covering the LDR turned on the LED. Heating the DHT22 triggered the buzzer at the set threshold. Manual buttons toggled devices remotely. Threshold changes took effect immediately. The hardware limitations did not affect core functionality.

All source code, wiring diagrams, and a demonstration video are included. This project successfully demonstrates a complete IoT workflow adapted to real physical constraints.