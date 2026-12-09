# GSM BASED SMART SECURITY SYSTEM USING LPC2129

# ABSTRACT

The GSM Based Smart Security System using LPC2129 is designed to provide secure door access through a One-Time Password (OTP) via SMS. This system uses an LPC2129 (ARM7) microcontroller and SIM900A GSM module for wireless communication. Initially, the LCD displays "SEND OTP REQUEST" and the red LED indicates that the door is closed. The user sends an SMS with the keyword "OTP" to the GSM module. The controller generates a random four-digit OTP and sends it to the user's mobile number. The LCD displays "OTP SENT". The user then replies with "OPEN XXXX", where XXXX is the received OTP. If the OTP is correct, the motor driver activates the DC motor to open the door, the green LED glows, the buzzer beeps once, and the LCD shows "ACCESS GRANTED". After 10 seconds, the door automatically closes. If the OTP is wrong, the buzzer sounds and the LCD displays "WRONG OTP" with the remaining attempts. After three wrong attempts, the system gets blocked for 30 seconds, and the LCD shows "SYSTEM BLOCKED". This low-cost and reliable model provides enhanced security for homes, lockers and restricted areas using GSM technology.# Bluetooth-Based Automatic Plant Watering and Soil Moisture Alert System Using LPC2129


# Components Used 
LPC2129 Microcontroller

GSM Module 

16×2 LCD Display

L293D Motor Driver

DC Motor

Buzzer

