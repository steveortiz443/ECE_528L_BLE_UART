# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Bluetooth Low Energy (BLE) Lab
The Bluetooth Low Energy (BLE) lab interfaces with the following:

* User LEDs of the TI MSP432 LaunchPad
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link](https://www.adafruit.com/product/2479)

## 1. Overview

This lab introduced students to the UART communication protocol and Bluetooth Low Energy, or BLE. Students wrote a UART driver for the Adafruit BLE module using the EUSCI_A3 module, then used the Bluefruit Connect App to send commands to the robot wirelessly. This included turning the RGB LED on and off, as well as driving the robot with the arrow buttons of the Control Pad. The lab also covers how to verify UART frames using an oscilloscope.

## 2. Components Used

- 1 MSP432 LaunchPad
- 1 USB-A to Micro-USB Cable
- 1 TI-RSLK MAX Chassis
- 1 Adafruit Bluefruit LE UART Friend
- 1 PMOD SWT
- 1 Oscilloscope
- 1 Oscilloscope Probe
- 1 Mobile Device with the Bluefruit Connect App

### Pin Connections

| Adafruit BLE UART Module | MSP432 LaunchPad Pin |
| --- | --- |
| MOD | P1.6 |
| CTS | GND |
| TXO | P9.6 (PM_UCA3RXD) |
| RXI | P9.7 (PM_UCA3TXD) |
| VIN | 3.3V |
| GND | GND |
| RTS, DFU | Not Connected |

## 3. Pre-Lab Questions

### 1. What is Bluetooth Low Energy (BLE)? How does it differ from regular Bluetooth in terms of power consumption and range?

BLE is a lightweight version of Bluetooth, introduced with Bluetooth 4.0 and aimed at small, low-power devices [1][2]. It uses far less power than regular Bluetooth, as it sends small packets and spends most of its time idle. This allows a device to run on something as small as a button-cell battery [1]. Regular Bluetooth is better suited for continuous data such as audio, and can reach over 100 m at its highest transmit power [1]. BLE devices typically work over a shorter range, though this depends on the transmit power and surroundings.

### 2. What does GAP stand for and what is its purpose? What is the difference between Peripheral and Central devices?

GAP stands for Generic Access Profile. It controls advertising and connections, which determines how devices find and interact with each other [2].

- **Peripheral** - A small, low-power device that advertises itself and waits for a connection. In this lab, this is the Adafruit BLE module.
- **Central** - A more powerful device, such as a phone or tablet, that scans for peripherals and starts the connection. In this lab, this is the device running Bluefruit Connect.

### 3. What is GATT in BLE, and how does it structure data exchange between connected devices?

GATT stands for Generic Attribute Profile. It defines how two connected devices send data back and forth, with the peripheral acting as the server that holds the data, and the central acting as the client that makes requests [2]. The data is organized as follows:

- **Profile** - A collection of services that together describe what a device does.
- **Service** - A group of related data, made up of one or more characteristics.
- **Characteristic** - A single data point, such as a sensor reading, that can be read or written.

### 4. What is an advertising packet in BLE and what information can it contain?

An advertising packet is a small packet that a peripheral repeatedly broadcasts so that nearby devices can find it. It holds up to 31 bytes of data, and an optional scan response can provide up to 31 more [2]. It can contain information such as the device name, the UUIDs of its services, its transmit power, and manufacturer specific data.

### 5. What is a UUID used for in BLE and why are 128-bit UUIDs used?

A UUID, or Universally Unique Identifier, is used to identify each service and characteristic. The shorter 16-bit UUIDs are reserved for those officially adopted by the Bluetooth SIG, while 128-bit UUIDs are used for custom ones [2]. With 128 bits, there are so many possible values that anyone can generate their own with practically no chance of it matching another [3].

### 6. What bit from which register determines if the UART data is received or transmitted MSB or LSB first?

The UCMSB bit (Bit 13) in the UCAxCTLW0 register [4]. Clearing it to '0' selects LSB first, while setting it to '1' selects MSB first. This lab uses LSB first.

### 7. Provide the mnemonic and primary module function for each pin listed.

| Pin | Mnemonic | Input Pin Primary Function | Output Pin Primary Function |
| --- | --- | --- | --- |
| P2.2 | PM_UCA1RXD / PM_UCA1SOMI | eUSCI_A1 UART RXD (direction controlled by eUSCI - Input) | eUSCI_A1 SPI slave out master in (direction controlled by eUSCI) |
| P2.3 | PM_UCA1TXD / PM_UCA1SIMO | eUSCI_A1 SPI slave in master out (direction controlled by eUSCI) | eUSCI_A1 UART TXD (direction controlled by eUSCI - Output) |
| P3.2 | PM_UCA2RXD / PM_UCA2SOMI | eUSCI_A2 UART RXD (direction controlled by eUSCI - Input) | eUSCI_A2 SPI slave out master in (direction controlled by eUSCI) |
| P3.3 | PM_UCA2TXD / PM_UCA2SIMO | eUSCI_A2 SPI slave in master out (direction controlled by eUSCI) | eUSCI_A2 UART TXD (direction controlled by eUSCI - Output) |

### 8. Write a void function named P2_2_and_P2_3_Init that takes no arguments and configures P2.2 and P2.3 to use primary function mode.

```c
void P2_2_and_P2_3_Init()
{
    P2->SEL0 |= 0x0C;
    P2->SEL1 &= ~0x0C;
}
```

## 4. Analysis and Results

### Task 6.1: UART Protocol Verification

The Fixed_Byte_Transmission function sends 0xAA, 0x55, 0xFF, and 0x00, with a delay of 1 second between each. The Transmission_Via_PMODSWT function sends one byte based on which switch is active.

Since the data is sent LSB first, the bits appear on the oscilloscope in reverse order from how they are normally written. Each frame begins with a start bit of '0', and ends with a stop bit of '1'.

| Byte | Sent By | Binary | Order on Oscilloscope (D0 to D7) |
| --- | --- | --- | --- |
| 0xAA | Part A, SW1 | 1010_1010 | 0101_0101 |
| 0x55 | Part A | 0101_0101 | 1010_1010 |
| 0xFF | Part A | 1111_1111 | 1111_1111 |
| 0x00 | Part A, any other combination | 0000_0000 | 0000_0000 |
| 0x10 | SW2 | 0001_0000 | 0000_1000 |
| 0xF0 | SW3 | 1111_0000 | 0000_1111 |
| 0x0F | SW4 | 0000_1111 | 1111_0000 |

At a baud rate of 9600, the expected duration of one bit is 1 / 9600 = 104.17 μs. The measured duration was **[ADD MEASURED VALUE] μs**.

### Task 6.2: Arrow Button Motor Control

The Decode_Controller_Packet function looks for the '!' header, then checks for a 'B' to confirm it is a button packet. It then reads the button number and state to select the motor function. The speed used is 4500 out of 15000 counts, which is a 30% duty cycle.

| Arrow Button | Pressed | Released |
| --- | --- | --- |
| Up ('5') | Move forward | Stop |
| Down ('6') | Move backward | Stop |
| Left ('7') | Rotate left | Stop |
| Right ('8') | Rotate right | Stop |

The checksum is not verified. It is instead discarded while the function looks for the next '!' header.

### Screenshots / Waveforms / Diagrams

**Figure 1: [File name: ece528L_lab4_uart_0xAA_Steve_Ortiz]**

![Figure 1](Screenshots/ece528L_lab4_uart_0xAA_Steve_Ortiz.png)

**Figure 2: [File name: ece528L_lab4_uart_0x55_Steve_Ortiz]**

![Figure 2](Screenshots/ece528L_lab4_uart_0x55_Steve_Ortiz.png)

**Figure 3: [File name: ece528L_lab4_uart_0xFF_Steve_Ortiz]**

![Figure 3](Screenshots/ece528L_lab4_uart_0xFF_Steve_Ortiz.png)

**Figure 4: [File name: ece528L_lab4_uart_0x00_Steve_Ortiz]**

![Figure 4](Screenshots/ece528L_lab4_uart_0x00_Steve_Ortiz.png)

**Figure 5: [File name: ece528L_lab4_swt_0xAA_Steve_Ortiz]**

![Figure 5](Screenshots/ece528L_lab4_swt_0xAA_Steve_Ortiz.png)

**Figure 6: [File name: ece528L_lab4_swt_0x10_Steve_Ortiz]**

![Figure 6](Screenshots/ece528L_lab4_swt_0x10_Steve_Ortiz.png)

**Figure 7: [File name: ece528L_lab4_swt_0xF0_Steve_Ortiz]**

![Figure 7](Screenshots/ece528L_lab4_swt_0xF0_Steve_Ortiz.png)

**Figure 8: [File name: ece528L_lab4_swt_0x0F_Steve_Ortiz]**

![Figure 8](Screenshots/ece528L_lab4_swt_0x0F_Steve_Ortiz.png)

**Figure 9: [File name: ece528L_lab4_swt_0x00_Steve_Ortiz]**

![Figure 9](Screenshots/ece528L_lab4_swt_0x00_Steve_Ortiz.png)

## 5. Demonstration

- [Wireless Control Demo](ADD_YOUTUBE_LINK_HERE) - Shows the robot moving forward, backward, left, and right using the arrow buttons, and stopping when they are released.

## 6. Known Issues or Limitations

The main limitation is that the BLE_UART_InChar function waits until a character is received. If the connection is lost while an arrow button is being held, the release packet never arrives, and the robot will continue moving. This was later addressed in the final project by adding a 400 ms timeout.

Another limitation is that the checksum is not verified, so a corrupted packet could be read as a valid button press.

## 7. References

1. Microchip, Introduction to Bluetooth Low Energy - https://developerhelp.microchip.com/xwiki/bin/view/applications/ble/introduction/
2. Adafruit, Introduction to Bluetooth Low Energy - https://learn.adafruit.com/introduction-to-bluetooth-low-energy
3. Wikipedia, Universally Unique Identifier - https://en.wikipedia.org/wiki/Universally_unique_identifier
4. MSP432P4xx SimpleLink Microcontrollers Technical Reference Manual
5. MSP432P401R Datasheet - https://www.ti.com/lit/ds/slas826e/slas826e.pdf
6. Adafruit Bluefruit LE Connect, Controller - https://learn.adafruit.com/bluefruit-le-connect/controller
7. ece528L_fall26_lab4_wireless_control_1.pdf
