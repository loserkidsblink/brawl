#include "revolution/os.h"

extern BOOL __OSInIPL;

typedef enum NWC24Err {
    NWC24_OK                    = 0,
} NWC24Err;

NWC24Err NWC24iPrepareShutdown(void);
NWC24Err NWC24iSynchronizeRtcCounter(BOOL);
s32 NWC24SuspendScheduler(void);

void __OSInitNet(void) {
    NWC24Err cur_err;
    s32 res;
    OSIOSRev iosRev;

    __OSGetIOSRev(&iosRev);

    if (iosRev.major <= 4 || iosRev.major == 9) {
        return;
    }

    cur_err = NWC24iPrepareShutdown();

    if (cur_err != NWC24_OK) {
        if (cur_err < NWC24_OK) {
            OSReport("Failed to register network shutdown function. %d\n", cur_err);
        }

        res = NWC24SuspendScheduler();
        if (res < NWC24_OK) {
            OSReport("Failed to suspend the WiiConnect24 scheduler. %d\n", res);
        }
    }

    if (!__OSInIPL) {
        cur_err = NWC24iSynchronizeRtcCounter(0);
        
        if (cur_err != NWC24_OK) {
            OSReport("Failed to synchronize time with network resource managers. %d\n", cur_err);
        }
    }
}

// The WiiConnect24 strings following the OSNet messages survive without
// their callers. See the same sequence in src/revolution/OS/OSNet.c.
__declspec(force_export) static char sPrepareShutdown[] = "NWC24iPrepareShutdown";
__declspec(force_export) static char sRequestDevice[] = "/dev/net/kd/request";
__declspec(force_export) static char sSuspendScheduler[] = "NWC24SuspendScheduler";
__declspec(force_export) static char sResumeScheduler[] = "NWC24ResumeScheduler";
__declspec(force_export) static char sRequestShutdown[] = "NWC24iRequestShutdown";
__declspec(force_export) static char sShutdownFailed[] = "NWC24Shutdown_: Give up!\n";
__declspec(force_export) static char sSetRtcCounter[] = "NWC24iSetRtcCounter_";
__declspec(force_export) static char sTimeDevice[] = "/dev/net/kd/time";
