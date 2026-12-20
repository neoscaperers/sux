#define FD_BASE     0x3f0
#define FD_STA      0
#define FD_STB      1
#define FD_DOR      2
#define FD_TDR      3
#define FD_MSR      4
#define FD_DSR      4
#define FD_FIFO     5
#define FD_DIR      7
#define FD_CCR      7

#define CMD_READTRACK   2
#define CMD_SPECIFY     3
#define CMD_SENSESTATUS 4
#define CMD_WRITEDATA   5
#define CMD_READDATA    6
#define CMD_RECALIBRATE 7
#define CMD_SENSEINTR   8
#define CMD_READID      10
#define CMD_FMTTRACK    13
#define CMD_DUMPREG     14
#define CMD_SEEK        15
#define CMD_VERSION     16
#define CMD_SCANEQUAL   17
#define CMD_PERPEND     18
#define CMD_CONFIG      19
#define CMD_LOCK        20
#define CMD_VERIFY      22
#define CMD_SCANLOWEQ   25
#define CMD_SCANHIEQ    29

#define CMD_MT          0x80
#define CMD_MF          0x40
#define CMD_SK          0x20

#define FD_IRQ      6
#define FD_DRQ      2
