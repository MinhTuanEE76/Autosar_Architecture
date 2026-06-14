#ifndef __CAN_INTERNAL_H
#define __CAN_INTERNAL_H


/**
 * @brief Enumration for CAN Driver states
 */
typedef enum
{
    CAN_UNINIT = 0U,
    CAN_READY
} Can_DriverStateType;

/**
 * @brief Enumeration for CAN error types
 * Description: This enumeration defines the possible error types that can occur during CAN communication.
 */
typedef enum
{
    CAN_ERROR_BIT_MONITORING1 = 0x01U,      //A 0 was transmitted and a 1 was readback
    CAN_ERROR_BIT_MONITORING2 = 0x02U,      //A 1 was transmitted and a 0 was readback, or a dominant level was expected but a recessive level was read back
    CAN_ERROR_BIT             = 0x03U,      //The HW detected a bit error during transmission or reception
    CAN_ERROR_CHECK_ACK_FAILED,             //Acknowledgment check failed
    CAN_ERROR_ACK_DELIMITER   ,             //Acknowledgement delimiter check failed
    CAN_ERROR_ARBITRATION_LOST,             //Arbitration lost during transmission
    CAN_ERROR_OVERLOAD        ,             //Overload condition occurred   
    CAN_ERROR_CHECK_FORM_FAILED,            //Form check failed (e.g., fixed format of the CAN frame is not met)    
    CAN_ERROR_CHECK_STUFFING_FAILED,        //Stuffing check failed (e.g., more than 5 consecutive bits of the same level were detected)
    CAN_ERROR_CHECK_CRC_FAILED,             //CRC check failed (e.g., the calculated CRC value does not match the received CRC value)
    CAN_ERROR_BUS_LOCK                      //Bus lock condition occurred (e.g., the CAN controller has entered a bus-off state due to excessive errors)
} Can_ErrorType;

#endif /*__can_internal_h*/