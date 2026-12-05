#include "controller.h"

s32 osPfsIsPlug(OSMesgQueue* queue, u8* pattern) {
    s32 result = 0;
    OSMesg message;
    u8 bitPattern;
    OSContStatus data[4];
    int channel;
    u8 bits = 0;
    int retries = 3;

    __osSiGetAccess();
    while (1) {
        __osPfsRequestData(0);
        result = __osSiRawStartDma(1, &D_8007BFC8);
        osRecvMesg(queue, &message, 1);
        result = __osSiRawStartDma(0, &D_8007BFC8);
        osRecvMesg(queue, &message, 1);
        __osPfsGetInitData(&bitPattern, data);
        for (channel = 0; channel < D_8007E609; channel++) {
            if ((data[channel].status & 4) == 0) {
                retries--;
                break;
            }
        }
        if (D_8007E609 == channel) {
            retries = 0;
        }
        if (retries < 1) {
            break;
        }
    }
    for (channel = 0; channel < D_8007E609; channel++) {
        if (data[channel].errno == 0 &&
            (data[channel].status & 1) != 0) {
            bits |= 1 << channel;
        }
    }
    __osSiRelAccess();
    *pattern = bits;
    return result;
}

void __osPfsRequestData(u8 command) {
    u8* ptr;
    OSContRequestFormat format;
    int index;

    D_8007E608 = command;
    for (index = 0; index < 16; index++) {
        ((u32*)&D_8007BFC8)[index] = 0;
    }
    D_8007BFC8.pifstatus = CONT_CMD_EXE;
    ptr = (u8*)&D_8007BFC8;
    format.dummy = CONT_CMD_NOP;
    format.txsize = CONT_CMD_REQUEST_STATUS_TX;
    format.rxsize = CONT_CMD_REQUEST_STATUS_RX;
    format.cmd = command;
    format.typeh = CONT_CMD_NOP;
    format.typel = CONT_CMD_NOP;
    format.status = CONT_CMD_NOP;
    format.dummy1 = CONT_CMD_NOP;
    for (index = 0; index < D_8007E609; index++) {
        *(OSContRequestFormat*)ptr = format;
        ptr += sizeof(format);
    }
    *ptr = CONT_CMD_END;
}

void __osPfsGetInitData(u8* pattern, OSContStatus* data) {
    u8* ptr;
    OSContRequestFormat format;
    int index;
    u8 bits = 0;

    ptr = (u8*)&D_8007BFC8;
    for (index = 0; index < D_8007E609;
         index++, ptr += sizeof(format), data++) {
        format = *(OSContRequestFormat*)ptr;
        data->errno = CHNL_ERR(format);
        if (data->errno == 0) {
            data->type = (format.typel << 8) | format.typeh;
            data->status = format.status;
            bits |= 1 << index;
        }
    }
    *pattern = bits;
}
