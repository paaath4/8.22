#include "can.h"
#include "dj_motor.h"
#include "ZDrive.h"

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef RxHeader = {0};
    uint8_t RxData[8] = {0};

    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);

    if (hcan->Instance == CAN1)
    {
        /* DJI电机反馈帧 0x201~0x208 */
        DJmotor_Receive(RxHeader, RxData);
    }
    else if (hcan->Instance == CAN2)
    {
        /* ZDrive反馈帧 */
        ZdriveReceive(RxHeader, RxData);
    }
}
