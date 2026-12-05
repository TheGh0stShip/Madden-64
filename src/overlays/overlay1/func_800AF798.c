typedef struct {
    char unk0[5];
    char name[8524 - 5];
} TeamData;

extern char *strcpy(char *dst, const char *src);

extern char D_8006E000[];
extern TeamData D_80080CE0[];

extern void func_800AB2D0(char *buf, short arg1);
extern int func_8004DF94(char *s);
extern void func_8002E65C(char *dst, char *src);
extern void func_800167FC(short arg0, char *buf);
extern short func_800B93D0(short arg0);

void func_800AB074(char *buf, short arg1, short arg2, short arg3, short arg4) {
    short n;
    short r;
    char *name;

    func_800AB2D0(buf, arg1);
    n = func_8004DF94(buf);
    func_8002E65C(buf + n, D_8006E000);
    n = func_8004DF94(buf);
    if (arg2 == 0) {
        strcpy(buf + n, "IN");
    } else if (arg2 > 0) {
        func_800167FC(arg2, buf + n);
    } else {
        strcpy(buf + n, "GL");
    }
    n = func_8004DF94(buf);
    buf[n++] = ' ';
    buf[n++] = 'O';
    buf[n++] = 'N';
    buf[n++] = ' ';
    buf[n] = '\0';
    r = func_800B93D0(arg3);
    if (r == 50) {
        func_800167FC(50, buf + func_8004DF94(buf));
        return;
    }
    if (arg3 < 0) {
        name = D_80080CE0[arg4].name;
    } else {
        name = D_80080CE0[(short)(arg4 ^ 1)].name;
    }
    func_8002E65C(buf + n, name);
    n = func_8004DF94(buf);
    buf[n++] = ' ';
    buf[n] = '\0';
    func_800167FC(r, buf + n);
}
