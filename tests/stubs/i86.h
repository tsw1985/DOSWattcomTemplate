/* I86.H - (Linux tests only) fake Watcom header: registers and int386 */
#ifndef I86_STUB_H
#define I86_STUB_H

struct WORD_REGISTERS { unsigned short ax, bx, cx, dx, si, di; };
struct BYTE_REGISTERS { unsigned char al, ah, bl, bh, cl, ch, dl, dh; };
union REGS {
    struct WORD_REGISTERS w;
    struct BYTE_REGISTERS h;
};

int int386(int interrupt_number, union REGS *in, union REGS *out);

#endif
