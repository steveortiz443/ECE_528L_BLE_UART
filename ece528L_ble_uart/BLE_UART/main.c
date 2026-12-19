/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author Steve Ortiz
 *
 */

#include <stdint.h>
#include <math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/BLE_UART.h"

// Initialize constant PWM duty cycle values for the motors
#define PWM_Nominal 3000

void Process_BLE_UART_Data(char BLE_UART_Buffer[]){
    if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN")){
        LED2_Output(RGB_LED_GREEN);
    }
    else if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF")){
        LED2_Output(RGB_LED_OFF);
    }
    else{
        printf("BLE UART Command Not Found\n");
    }
}

void Fixed_Byte_Transmission(void){
    BLE_UART_OutChar(0xAA);
    Clock_Delay1ms(1000);
    BLE_UART_OutChar(0x55);
    Clock_Delay1ms(1000);
    BLE_UART_OutChar(0xFF);
    Clock_Delay1ms(1000);
    BLE_UART_OutChar(0x00);
    Clock_Delay1ms(1000);
}

void Transmission_Via_PMODSWT(uint8_t switch_status)
{
    switch(switch_status)
    {
        case 0x01:
        {
            BLE_UART_OutChar(0xAA);
            Clock_Delay1ms(1000);
            break;
        }

        case 0x02:
        {
            BLE_UART_OutChar(0x10);
            Clock_Delay1ms(1000);
            break;
        }

        case 0x04:
        {
            BLE_UART_OutChar(0xF0);
            Clock_Delay1ms(1000);
            break;
        }

        case 0x08:
        {
            BLE_UART_OutChar(0x0F);
            Clock_Delay1ms(1000);
            break;
        }

        default:
        {
            BLE_UART_OutChar(0x00);
            Clock_Delay1ms(1000);
        }
    }
}


//void BLE_UART_InPacket(char *buffer_pointer, uint16_t buffer_size)
//{ int length = 0;
//int string_size = 0;
//
//// Read the last received data from the UART Receive Buffer
//char character = BLE_UART_InChar();
//
//// Check if the received character is a carriage return. Otherwise,
//// if it is a valid character, then store it in BLE_UART_Buffer in Main.
//// FOr each valid character, increment the string_size variable which will
//// indicate how many characters have been detected from the BLE UART Module
//while(character != 0x21){
//    //Remove the character from the buffer if the received character is a backspace character
//    if (character == BS){
//        if (length){
//            buffer_pointer--;
//            length--;
//            BLE_UART_OutChar(BS);
//        }
//    }
//    // Otherwise, if there are more characters to be read, store them in the buffer
//    else if (length < buffer_size){
//        *buffer_pointer = character;
//        buffer_pointer++;
//        length++;
//        string_size++;
//    }
//    character = BLE_UART_InChar();
//}
//
//*buffer_pointer = 0;
//
//return string_size;
//}

//void Process_BLE_UART_Data(char BLE_UART_Buffer[]){
//    if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN")){
//        LED2_Output(RGB_LED_GREEN);
//    }
//    else if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF")){
//        LED2_Output(RGB_LED_OFF);
//    }
//    else{
//        printf("BLE UART Command Not Found\n");
//    }
//}
void Decode_Controller_Packet()
{
    char character = BLE_UART_InChar();
    if(character == '!'){
        character = BLE_UART_InChar();
        if(character == 'B'){
            character = BLE_UART_InChar();
            char character2 = BLE_UART_InChar();
            if(character2 == '1'){
                switch(character)
                    {
                        case '5':{
                            Motor_Forward(4500, 4500);
                            break;
                        }
                        case '6':{
                            Motor_Backward(4500, 4500);
                            break;
                        }
                        case '7':{
                            Motor_Left(4500, 4500);
                            break;
                        }
                        case '8':{
                            Motor_Right(4500, 4500);
                            break;
                        }
                    }
            }
            else if(character2 == '0'){
                Motor_Stop();
                return;
            }
            else{
                Motor_Stop();
                return;
            }
        }
        else{
            return;
        }
    }
    else{
        return;
    }
}

int main(void)
{
    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize the RGB LED on the MSP432 microcontroller
    LED2_Init();

    // Initialize the PMOD SWT module
    PMOD_SWT_Init();

    // Initialize the EUSCI_A0_UART module
    EUSCI_A0_UART_Init_Printf();

    // Initialize the Adafruit Bluefruit LE UART Friend module
    BLE_UART_Init();

    // Initialize the DC motors
    Motor_Init();

    // Initialize a Buffer that will be used to receive command string from the BLE module
    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};

    // Enable the interrupts used by the modules
    EnableInterrupts();

    // Provide a short delay after initialization and reset the BLE module
    Clock_Delay1ms(1000);
    BLE_UART_Reset();

    // Send a message to the BLE module to check if the connection is stable
    BLE_UART_OutString("BLE UART Active\r\n");
    Clock_Delay1ms(1000);


    while(1)
    {
        // Initial Transmission check


//        int string_size = BLE_UART_InString(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);

//        printf("BLE UART Data: ");

//        for (int i = 0; i < string_size; i++){
//            printf("%c", BLE_UART_Buffer[i]);
//        }

//        printf("\n");

//        Process_BLE_UART_Data(BLE_UART_Buffer);

//        6.1 Part A
//        Fixed_Byte_Transmission();

//       6.1 Part B
//        uint8_t switch_status = Get_PMOD_SWT_Status();
//        Transmission_Via_PMODSWT(switch_status);
//        Clock_Delay1ms(100);

//       6.2 Arrow Button Motor Control
        Decode_Controller_Packet();

    }
}
