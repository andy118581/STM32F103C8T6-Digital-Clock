\# STM32F103C8T6 Digital Clock



An embedded digital clock project developed using the STM32F103C8T6 microcontroller and C language. This project demonstrates fundamental MCU peripheral control, interrupt handling, GPIO-based Software I2C communication, and state machine design.

## Demo Video

[Watch STM32F103C8T6 Digital Clock Demo](https://youtu.be/m6a9TRNEBNc)


\## 1. Hardware Platform



| Component | Description |

|---|---|

| Microcontroller | STM32F103C8T6 |

| System Clock | 72 MHz |

| External Crystal | 8 MHz |

| Display | 0.96-inch OLED |

| Input | Push Buttons |

| Sensor | Photoresistor Module |

| Development Environment | Keil MDK |

| Compiler | ARMCC 5 |

| Peripheral Library | STM32 Standard Peripheral Library |

| Programming Language | C |



\## 2. Features



\- \*\*Digital Clock:\*\* Uses Timer interrupts to implement software-based timekeeping.

\- \*\*OLED Display:\*\* Displays clock information through GPIO-based Software I2C communication.

\- \*\*External Interrupts:\*\* Uses EXTI and NVIC to handle external interrupt events and configure interrupt priorities.

\- \*\*Time Adjustment:\*\* Implements a button-based state machine for adjusting clock settings.

\- \*\*Light Detection:\*\* Uses a photoresistor module to control OLED display behavior according to ambient brightness.

\- \*\*Buzzer Alarm:\*\* Integrates a buzzer for alarm notification.



\## 3. Peripheral Implementation



| Peripheral | Implementation |

|---|---|

| GPIO | Controls LEDs, buttons, buzzer, and OLED signal lines |

| RCC | Configures the system clock |

| Timer | Generates periodic interrupts for timekeeping |

| EXTI | Handles external interrupt events |

| NVIC | Configures interrupt priority |

| Software I2C | Uses GPIO pins to communicate with the OLED |

| State Machine | Manages button-based time adjustment |



\## 4. Project Structure



```text

STM32 電子時鐘專題/

│

├── Hardware/

│   ├── Key.c / Key.h

│   ├── LED.c / LED.h

│   ├── LightSensor.c / LightSensor.h

│   ├── OLED.c / OLED.h

│   └── OLED\_Font.h

│

├── Library/

│   └── STM32 Standard Peripheral Library

│

├── Start/

│   └── Startup files

│

├── System/

│   ├── Delay.c / Delay.h

│   └── Timer.c / Timer.h

│

├── User/

│   ├── main.c

│   ├── stm32f10x\_conf.h

│   └── stm32f10x\_it.c / stm32f10x\_it.h

│

└── Project.uvprojx

```



\## 5. Technical Highlights



\### Timer and Interrupt Handling

\- Configures timer peripherals to generate periodic interrupts.

\- Implements software-based timekeeping using timer interrupt routines.

\- Uses EXTI and NVIC for external interrupt handling and priority configuration.



\### GPIO-Based Software I2C

\- Implements OLED communication using GPIO-controlled SCL and SDA signals.

\- Uses GPIO open-drain configuration for I2C signal control.

\- Practices fundamental I2C communication timing and signal handling.



\### State Machine Design

\- Implements a state machine for button-based time adjustment.

\- Separates time-setting operations into different states.



\### Hardware Integration

\- Integrates OLED display, buttons, buzzer, and photoresistor module.

\- Combines peripheral control and application logic into a functional embedded project.



\## 6. Development Environment



\- Keil MDK

\- ARMCC 5

\- STM32 Standard Peripheral Library

\- STM32F103C8T6 Development Board



To build the project, open `Project.uvprojx` with Keil MDK, compile the source files, and download the generated firmware to the target microcontroller.



\## 7. Learning Objectives



This project was developed to practice MCU firmware development concepts, including:



\- STM32 microcontroller architecture

\- Clock configuration and peripheral initialization

\- GPIO control

\- Timer and interrupt handling

\- EXTI and NVIC configuration

\- GPIO-based Software I2C communication

\- State machine design

\- Hardware and software integration

