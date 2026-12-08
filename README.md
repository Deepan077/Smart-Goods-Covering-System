# Smart Goods Covering System for Heavy Vehicles

An IoT mini project that explores how a motorized tarpaulin can protect truck cargo when weather changes. The bench prototype uses an ESP8266 NodeMCU to read a rain sensor and control a geared motor through an L298N driver. An optional Blynk dashboard lets an operator request deployment or retraction remotely.

## How the prototype works

1. The NodeMCU samples the rain sensor and waits for a stable change.
2. A change to wet requests a deployment pulse. A change to dry requests a retraction pulse.
3. The L298N drives the motor in the requested direction for a short interval. The controller then switches both drive inputs off.
4. With Blynk configured, momentary buttons can request the same actions. Weather sensing runs on the controller when Wi-Fi is unavailable.

~~~mermaid
flowchart LR
    Sensor["Digital rain sensor"] --> Controller["ESP8266 NodeMCU"]
    App["Optional Blynk controls"] --> Controller
    Controller --> Driver["L298N motor driver"]
    Driver --> Roller["Geared motor and tarpaulin roller"]
~~~

## Hardware and software

| Component | Role |
| --- | --- |
| ESP8266 NodeMCU | Reads the sensor, runs the control logic, and handles optional Wi-Fi |
| Digital rain sensor | Sends a wet or dry signal to the controller |
| L298N motor driver | Controls the direction of the geared DC motor |
| 12 V geared DC motor and roller | Move the tarpaulin in the prototype design |
| Arduino IDE and ESP8266 board support | Build and upload the C++ sketch |
| Blynk device and dashboard | Optional manual control using virtual pins |

The sketch uses NodeMCU pin labels **D7** for the sensor input, **D5** for the retraction drive input, and **D6** for the deployment drive input. These are the sketch's logical signals. Verify the sensor output level and motor direction on the bench before connecting a mechanism.

## Run the firmware

1. Open [SmartGoodsCoveringSystem.ino](firmware/SmartGoodsCoveringSystem/SmartGoodsCoveringSystem.ino) in Arduino IDE. Install ESP8266 board support and select **NodeMCU 1.0 (ESP-12E Module)**.
2. For local rain sensing, build the sketch as supplied. If your rain module outputs HIGH when wet, update the `kWetLevel` setting.
3. To enable remote control, install the Blynk library and copy [secrets.example.h](firmware/SmartGoodsCoveringSystem/secrets.example.h) to `secrets.h` in the sketch folder. Fill in your own device token and Wi-Fi details. Git ignores the local secrets file.
4. In Blynk, configure momentary buttons for **V5** (deploy) and **V6** (retract). Open the Serial Monitor at **9600 baud** for motion and sensor logs.

## Prototype limits and future work

The sketch is adapted from the report's sample code for a bench demonstration. The 500 ms motor pulse is a command duration. The controller does not measure the position of the cover. Vehicle installation would require a separate design with mechanical limits and independent safety controls.

The report discusses broader ideas such as fleet monitoring, additional environmental sensors, and solar charging. Its performance chapter describes the academic prototype and predicted results.

## Project team

**Abinaya S, Ajmal Adhif A, and Deepan R**  
B.E. Computer Science and Engineering, Velalar College of Engineering and Technology, May 2025.

Source: *Smart Goods Covering System for Heavy Vehicles*, mini project report, especially Chapter 4 and Appendix 1.
