#include "types.h"

typedef struct VoiceSub {
    u8 pad[0x14];
    u32 flags;
} VoiceSub;
typedef struct VoiceObj {
    u8 pad0[0x24];
    VoiceSub *sub;
    u16 state;
    u8 pad2a[0x68 - 0x2A];
    u8 active;
} VoiceObj;
typedef struct TeamRecord {
    u8 pad[0x2131];
    u8 voice;
    u8 tail[0x1A];
} TeamRecord;

typedef union VoiceCommand {
    struct {
        u8 opcode;
        u8 operand;
    } header;
    u8 bytes[4];
} VoiceCommand;

extern u16 D_8006B7AA;
extern u16 D_8008B672;
extern u16 D_80088AE4;
extern s8 D_8008B618;
extern s16 D_80089320;
extern u16 D_800886E0;
extern TeamRecord D_80080C90[];
extern u8 D_80072C1C[60];
extern VoiceObj *D_80085040[][22];

extern s32 func_800393E0(u8 value);
extern void func_800E1C98(VoiceObj *);
extern void audio_record_remap(u8 *);
extern void func_800E1B00(VoiceObj *, u8 *);
extern void func_80037AFC(u8 *);
extern void func_80037F08(s16);
extern void func_800380D4(s16);
extern void func_80037DA4(s16);
extern void func_800E1BCC(VoiceObj *object, s32 argument);

void audio_voice_update(u16 slot, u8 *commands)
{
    VoiceCommand command;
    VoiceObj *actor;
    u16 team;
    VoiceObj *target;
    u16 i;
    s16 local;
    u8 *fixed_command;
    u8 b;
    s8 n;

    local = 0;
    if (D_8006B7AA & 0x2000) {
        local = (s16)func_800393E0(D_80080C90[slot].voice) != 0;
    }
    /* The header selects variable-length or four-byte commands. */
    if (commands[0] & 0x80) {
        commands += 6;
        for (i = 0; i < D_8008B672 / 2; i++) {
            actor = D_80085040[slot][i];
            actor->sub->flags |= 0x200;
            if (!(actor->state & 0x10)) {
                func_800E1C98(actor);
            } else {
                actor->active = 0;
            }
            command.header.opcode = 0;
            do {
                b = *commands++;
                command.header.opcode = b & 0x7F;
                for (n = 0; n < (s8)D_80072C1C[command.bytes[0]]; n++) {
                    command.bytes[1 + n] = *commands++;
                }
                if (D_80088AE4 == slot && local == 1) {
                    audio_record_remap(command.bytes);
                }
                func_800E1B00(actor, command.bytes);
                func_80037AFC(command.bytes);
                command.header.opcode = b;
            } while (!(b & 0x80));
        }
    } else {
        fixed_command = commands + 6;
        for (i = 0; i < D_8008B672 / 2; i++) {
            actor = D_80085040[slot][i];
            actor->sub->flags |= 0x200;
            if (!(actor->state & 0x10)) {
                func_800E1C98(actor);
            } else {
                actor->active = 0;
            }
            command.header.opcode = 0;
            do {
                command.header.opcode = fixed_command[0] & 0x7F;
                command.bytes[1] = fixed_command[1];
                command.bytes[2] = fixed_command[2];
                command.bytes[3] = fixed_command[3];
                if (D_80088AE4 == slot && local) {
                    audio_record_remap(command.bytes);
                }
                func_800E1B00(actor, command.bytes);
                func_80037AFC(command.bytes);
                command.header.opcode = fixed_command[0];
                fixed_command += 4;
            } while (!(command.bytes[0] & 0x80));
        }
    }
    if (local == 1 && D_80088AE4 == slot) {
        func_80037F08(slot);
        func_800380D4(slot);
    }
    if (D_8008B618 == 1) {
        func_80037DA4(slot);
    }
    if (D_80089320 != -1) {
        team = D_800886E0;
        command.header.operand = 1;
        command.header.opcode = 1;
        for (i = 0; i < 11; i++) {
            target = D_80085040[(s16)team][i];
            if (!(target->state & 0x10)) {
                func_800E1BCC(target, (s32)(u32)command.bytes);
            }
        }
    } else {
        team = D_80088AE4;
        command.header.operand = 6;
        command.header.opcode = 1;
        for (i = 0; i < 11; i++) {
            target = D_80085040[(s16)team][i];
            if (!(target->state & 0x10)) {
                func_800E1BCC(target, (s32)(u32)command.bytes);
            }
        }
        team = D_800886E0;
        command.header.opcode = 1;
        {
            s16 t = team;
            s32 k = t + 2;
            for (i = 1; i < 11; i++) {
                command.header.operand = (((i < 6) ? 6 - i : i - 5) * k) / 2 + t * 2;
                target = D_80085040[t][i];
                if (!(target->state & 0x10)) {
                    func_800E1BCC(target, (s32)(u32)command.bytes);
                }
            }
        }
    }
}
