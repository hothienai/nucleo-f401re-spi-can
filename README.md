# 🎯 NUCLEO F401RE BOARD AS AN ECU + FREERTOS + SPI EXTERNAL CAN + COMSTACK + SAMPLE APP
🚀 Lightweight ECU template for beginners on NUCLEO-F401RE with FreeRTOS, SPI external CAN (MCP2515), super simple ComStack modules, and a minimal sample app.

![Hardware Setup Real Picture](docs/HW_Setup_RealPicture.jpg)

## 📁 Main Folders

- **`docs/`** — Place project documentation here.
- **`scripts/`** — Contains debugger configuration and SavvyCAN support files.
- **`source/`** — Contains the STM32 firmware, configuration, drivers, and communication modules.

## 🏗️ Designs

### 🔌 Hardware Setup Block Diagram
![Hardware Setup Block Diagram](docs/HwSetupBlockDiagram.png)

### 📦️ Software Architecture Design
![Software architecture design placeholder](docs/SwArchitectureDesign.png)

## 📝 Issue Records
### ⚡ SPI and MCP2515
- If SPI pulses are hard to capture, adjust the logic analyzer's sample rate.
- The MCP2515 supports SPI clocks up to 10 MHz. Use SPI2 to initialize it and verify communication.
- Reset the MCP2515 before configuring its registers.
- Manage its 3 transmit and 2 receive buffers to prevent them from filling up.
- Check the crystal frequency (8 or 16 MHz) when calculating the CAN baud rate.
- Ensure the module has enough power; 5 V is recommended for the TJA1050 transceiver.

### 📊 Logic Analyzer
- Analyzer captures may be inaccurate or undecodable. Compare results with a CANable 2.0 and SavvyCAN.

## 🔗 References
- [MCP2515 Driver](https://github.com/eziya/STM32_SPI_MCP2515)
- [CMP2515 Datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/MCP2515-Stand-Alone-CAN-Controller-with-SPI-20001801J.pdf)
- [MB Time Calculator](https://intrepidcs.com/products/free-tools/mb-time-calculator/)