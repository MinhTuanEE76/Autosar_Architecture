#include "ScheM_Can.h"
#include "stm32f407xxx_can.h"

extern Can_ControllerStateType Can_ControllerState[CAN_MAX_CONTROLLERS];

extern CAN_Reg_TypeDef_t* Can_ControllerInstance[CAN_MAX_CONTROLLERS];


/*This 2-demention array is imported from Can.c use to read status and swPduHandle of specific Tx Mailbox*/
extern Can_TxMailboxContextType Can_TxMailboxContext[CAN_NUMBER_CONTROLLERS][CAN_NUMBER_TX_MAILBOXES];

static const uint8 ShceMCan_MailboxId[] = 
{
    CAN_TX_MAILBOX_0,
    CAN_TX_MAILBOX_1,
    CAN_TX_MAILBOX_2
};


/**
 * @brief: This function performs the polling of TX confirmation when CAN_TX_PROCESSING is set
 * to POLLING
 */
void Can_MainFunction_Write(void)
{
    for(uint8 i = 0 ; i < CAN_NUMBER_CONTROLLERS ; i++)
    {
        for(uint8 j = 0 ; j < CAN_NUMBER_TX_MAILBOXES ; j++)
        {
            switch(j)
            {
                case CAN_TX_MAILBOX_0:
                    if(Can_ControllerInstance[i]->TSR & CAN_TSR_RQCP0)
                    {
                        if(Can_ControllerInstance[i]->TSR & CAN_TSR_TXOK0)
                        {
                            if(Can_TxMailboxContext[i][j].Busy == TRUE)
                            {
                                CanIf_TxConfirmation(Can_TxMailboxContext[i][j].SwPduHandle);
                            }
                        }
                        /*release Context*/
                        Can_TxMailboxContext[i][j].Busy = FALSE;
                        /*clear RQCP*/
                        Can_ControllerInstance[i]->TSR |= CAN_TSR_RQCP0;
                    }
                    break;

                case CAN_TX_MAILBOX_1:
                    if(Can_ControllerInstance[i]->TSR & CAN_TSR_RQCP1)
                    {
                        if(Can_ControllerInstance[i]->TSR & CAN_TSR_TXOK1)
                        {
                            if(Can_TxMailboxContext[i][j].Busy == TRUE)
                            {
                                CanIf_TxConfirmation(Can_TxMailboxContext[i][j].SwPduHandle);
                            }
                        }
                        /*release Context*/
                        Can_TxMailboxContext[i][j].Busy = FALSE;
                        /*clear RQCP*/
                        Can_ControllerInstance[i]->TSR |= CAN_TSR_RQCP1;
                    }
                    break;

                case CAN_TX_MAILBOX_2:
                    if(Can_ControllerInstance[i]->TSR & CAN_TSR_RQCP2)
                    {
                        if(Can_ControllerInstance[i]->TSR & CAN_TSR_TXOK2)
                        {
                            if(Can_TxMailboxContext[i][j].Busy == TRUE)
                            {
                                CanIf_TxConfirmation(Can_TxMailboxContext[i][j].SwPduHandle);
                            }
                        }
                        /*release Context*/
                        Can_TxMailboxContext[i][j].Busy = FALSE;
                        /*clear RQCP*/
                        Can_ControllerInstance[i]->TSR |= CAN_TSR_RQCP2;
                    }
                    break;
                
                default:
                    break;
            }
        }
    }
}

#define RX_FIFO_BUFFER_SIZE   8U /*uint in byte*/
static uint8 Rxfifo_Buffer[RX_FIFO_BUFFER_SIZE];
/**
 * 
 */
static void inline ScheMCan_lHwReadRxFifo0(uint8 ControllerId)
{
    if(Can_ControllerInstance[ControllerId]->RF0R & CAN_RF0R_FMP0)
    {
        /*At here at least one message is pending in the FIFO*/
        

    }
}

static void inline ScheMCan_lHwReadRxFifo1(uint8 ControllerId)
{
    
}

/**
 * 
 */
static inline void ScheMCan_lGetFrameFromRxFifo(uint8 ControllerID, uint8 RxFifoID)
{
    switch(RxFifoID)
    {
        case CAN_RX_FIFO0:
            ScheMCan_lHwReadRxFifo0(ControllerID);
            break;
        case CAN_RX_FIFO1:
            ScheMCan_lHwReadRxFifo1(ControllerID);
            break;
    }
}
/**
 * @brief: This function performs the polling of RX indication when CAN_RX_PROCESSING is set
 * to POLLING
 */
void Can_MainFunction_Read(void)
{
    for(uint8 i = 0 ; i < CAN_NUMBER_CONTROLLERS ; i++)
    {
        
    } 
}