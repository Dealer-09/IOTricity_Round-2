# Arnab's IoT Direction System
### Hackathon Competition Entry

A smart joystick-based directional system that transforms basic hardware into a connected IoT device with LED visualization and cloud dashboard integration.

## Competition Highlights

### **Problem Statement Solution**
> *"Arnab always confuses people with his complicated directions... he needs a simple system that clearly shows directions"*

**Our Solution:** Joystick-based direction control + LED visualization + cloud dashboard updates.

### **Innovation Stack**
- **Joystick Control:** Simple analog joystick for direction input
- **LED Visualization:** Clear feedback for left, right, forward, backward
- **IoT Communication:** WiFi + MQTT (ESP32) or Blynk (ESP8266) for cloud updates
- **Dashboard:** Real-time status via Blynk app or MQTT dashboard

## Quick Demo Setup

### **Setup:**
1. Flash [esp32_enhanced_code.ino](esp32_enhanced_code.ino) to ESP32 for MQTT cloud integration
2. Flash [Traffic_Control_Code.ino](Traffic_Control_Code.ino) to ESP8266 for Blynk dashboard
3. Connect joystick and LEDs as per pin assignments in code
4. Configure WiFi credentials in code files

### **See It In Action:**
- Move joystick to control LEDs
- Watch real-time updates on Blynk app (ESP8266) or MQTT dashboard (ESP32)
- System supports basic direction commands: left, right, forward, backward, stop

## Technical Architecture

```
Joystick → ESP32/ESP8266 → WiFi → MQTT/Blynk → LEDs + Dashboard
```

### **Core Components:**
- **esp32_enhanced_code.ino** - ESP32 code for MQTT integration
- **Traffic_Control_Code.ino** - ESP8266 code for Blynk dashboard
- **LEDs + Joystick** - Hardware interface

## Supported Commands

| **Type**      | **Examples**         |
|---------------|---------------------|
| Directional   | left, right, forward, backward, stop |

## Features

- Joystick-based direction detection
- LED feedback for each direction
- WiFi connectivity for cloud updates
- MQTT/Blynk dashboard integration
- Timeout for LED auto-off

## Competition Advantages

- Simple, user-friendly interface
- Real-time feedback and dashboard updates
- Works with existing hardware
- Scalable to multiple devices

---

*"Making Arnab's directions crystal clear with IoT LEDs!"* 