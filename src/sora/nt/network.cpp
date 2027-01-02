#define NT_SHARED_SYNC_LAYOUT
#define MU_NAME_CPP // BYTES: the null m_next of the return status callback base
#include <gf/gf_callback.h>
#include <gf/gf_system_callback.h>
#include <nt/nt_report.h>

// BYTES: the callback headers set the order of the weak vtables. Declare ntShutdown
// after NtReport and before Network to place their tables at 0x8045F40C and 0x8045F400.
class ntShutdown : public gfReturnStatusCallback {
public:
    virtual bool returnStatus() const;
};

#include <revolution/OS/OSMutex.h>
#include <nt/nt_offline.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <ip/ip_switch.h>
#include <nt/network.h>
#include <nt/nt_match.h>
#include <nt/nt_net_report.h>
#include <nt/nt_send.h>
#include <nt/nt_tr.h>
#include <gf/gf_shutdown_manager.h>
#include <gf/gf_trigger_callback.h>
#include <string.h>
#include <types.h>

extern const char lbl_8045F490[];
extern u8 lbl_805A0414;
extern NtMatching* lbl_805A0434;
extern u8 lbl_805A03E4;
extern u16 lbl_805A040A;
// The constructor and create of NtMatching, by symbol name until include/nt/nt_match.h (in an open pull request) can declare them.
extern "C" void* __ct__10NtMatchingFv(void* matching);
extern "C" void create__10NtMatchingFb(NtMatching* matching, bool restart);
extern "C" void decodeCmd__4NtTrFUcPUcl(u8 aid, u8* buffer, s32 size); // NtTr::decodeCmd; include/nt/nt_tr.h is in the same pull request

// Starts the end of the network when the game resets.
// HYPOTHESIS: a gfTriggerCallback, like the other callback of the shutdown manager (gfHomeMenu). The static initialiser
// has the trace of an inlined constructor between gfCallBack's and this one.
class ntResetCallback : public gfTriggerCallback {
public:
    virtual void userProc() {
        Network* network = &g_Network;
        if (network != NULL) {
            if (gUnk805a03d8 == 0) {
                network->unk14 = 2;
                return;
            }
            network->unk14 = 0;
            if (ipSwitch::getInstance()->m_source != 1) {
                network->unk18 = 1;
                return;
            }
            network->unk18 = 30;
            network->m_shared->ntRequestExit(0x65);
        }
    }
    virtual ~ntResetCallback() { }
};

// Tells the shutdown manager when the network has ended.
class ntReturnStatusCallback : public gfReturnStatusCallback {
public:
    virtual bool returnStatus() const {
        Network* network = &g_Network;
        if (network == NULL) {
            return true;
        }
        if (!NtBase::isMatchStatusOnline()) {
            return true;
        }
        switch (network->unk14) {
        case 0:
            if (ipSwitch::getInstance()->m_source == 1) {
                if (--network->unk18 > 0) {
                    return false;
                }
            }
            netReport(lbl_8045F490);
            network->disconnectAll(false);
            network->unk14 = 1;
            network->unk18 = 3;
        case 1:
            if (--network->unk18 > 0) {
                return false;
            }
            network->unk14 = 2;
        }
        return true;
    }
};

Network* lbl_805A03B0;
bool s_isShutdownRegistered; // HYPOTHESIS: name; the two callbacks are registered once
Network g_Network;
ntResetCallback s_resetCallback;
ntReturnStatusCallback s_returnStatusCallback;

Network::~Network() {
}

void Network::setLocalDataSize(u16 size) {
    lbl_805A040A = size;
}

static inline NtMatching* newMatching() {
    void* matching = operator new(0x3558, Heaps::Network);
    if (matching != NULL) {
        matching = __ct__10NtMatchingFv(matching);
    }
    return static_cast<NtMatching*>(matching);
}

// HYPOTHESIS: a 32-character key and its end.
static inline void setMatchingKey(NtMatching* matching, const char* key) {
    matching->_pad33CF[0x20] = 0;
    matching->_pad33CF[0] = 0;
    strncpy(reinterpret_cast<char*>(matching->_pad33CF), key, 0x20);
}

void Network::create(bool restart) {
    NtBase::clearWork();
    if (m_userData == NULL) {
        m_report = new (Heaps::Network) NtReport;
        m_report->createWork();
        if (!s_isShutdownRegistered) {
            s_isShutdownRegistered = true;
            g_gfShutdownManager.unk4.add(&s_resetCallback);
            g_gfShutdownManager.unk8.add(&s_returnStatusCallback);
            unk18 = 0;
        }
    }
    lbl_805A03B0 = &g_Network;
    m_restart = false;
    if (gUnk805a03d8 != 0) {
        netReport("Network env already created\n");
        return;
    }
    m_matching = newMatching();
    create__10NtMatchingFb(m_matching, restart);
    m_shared = new (Heaps::Network) NtShared;
    m_shared->create(lbl_805A040A);
    m_tr = new (Heaps::Network) NtTr;
    m_tr->create();
    m_shared->m_decodeCallback = decodeCmd__4NtTrFUcPUcl;
    setMatchingKey(lbl_805A0434, "SbxDef7C26 ");
    resetMatching();
    gUnk805a03d8 = 2;
}

void Network::shutdown() {
    netReport("Network::shutdown\n");
    gUnk805a03d8 = 7;
    m_matching->shutdown();
}

namespace jj_80146574 {

class Class_8042B6D0 {
public:
    virtual void fn_8004805C(int);
};

extern "C" void fn_80149EF8(u8*);
extern "C" void fn_80143C44(NtTr*);

// NtMatching still lacks a declared virtual destructor. Keep its original virtual call.
extern "C" void fn_80146574(Network* self) {
    if (gUnk805a03d8 == 0) {
        netReport("Network env not found\n");
        return;
    }
    netReport("ネットワーク環境を開放します。\n");
    ntFriendInfo* info = ntFriendInfo::getInstance();
    info->unk0->unk450[0x127] = 2;
    self->m_matching->unk33F4 = 1;
    fn_80149EF8(reinterpret_cast<u8*>(self->m_matching));
    if (self->m_matching != 0) {
        reinterpret_cast<Class_8042B6D0*>(self->m_matching)->fn_8004805C(1);
    }
    self->m_matching = 0;
    fn_80143C44(self->m_tr);
    delete self->m_tr;
    self->m_tr = 0;
    self->m_shared->destroy();
    delete self->m_shared;
    self->m_shared = 0;
    self->m_report->destroyWork();
    delete self->m_report;
    self->m_report = 0;
    gUnk805a03d8 = 0;
}
}

void Network::resetMatching() {
    if (gUnk805a03d8 != 3) {
        netReport("ネットワーク状態がオンラインではありません\n");
        return;
    }
    g_NtSend->clearSendBuffer();
    m_matching->resetWork();
    m_tr->init(false);
    m_shared->init();
}

int Network::startMatching(int mode, int maxNodes, int minNodes) {
    if (gUnk805a03d8 != 3) {
        netReport("startMatching: _netCondがCOND_ONLINEではありません。%d\n", gUnk805a03d8);
        return 0;
    }
    unk1C = mode;
    unk20 = maxNodes;
    unk24 = minNodes;
    resetMatching();
    lbl_805A0434->startMatching(mode, maxNodes, minNodes);
    gUnk805a03d8 = 4;
    return 1;
}

bool Network::retryMatching(int arg1, int arg2) {
    if (gUnk805a03d8 != 3) {
        netReport("startMatching: _netCondがCOND_ONLINEではありません。%d\n", gUnk805a03d8);
        return false;
    }
    g_NtAIDBitmap = 0;
    lbl_805A0414 = 0;
    lbl_8059E742 = 0xFF;
    lbl_8059E745 = 0xFF;
    unk1C = arg1;
    unk20 = arg2;
    unk24 = 0;
    lbl_805A0434->retryMatching(arg1, arg2);
    gUnk805a03d8 = 4;
    return true;
}

extern OSMutex lbl_8049EC30;
extern s32 lbl_805A03E8;
extern "C" int fn_80149644(char* self);
extern "C" bool fn_800CD340(muWifiInterfaceTask* task);
void netMinReport(const char*, ...);
extern "C" void fn_80146950(Network* network);

bool Network::disconnectAll(bool restart) {
    int value = gUnk805a03d8;
    if (value < 3 || value >= 7) {
        netReport("disconnectAll: _netCondがCOND_ONLINEではありません。\n");
        return false;
    }
    if (value == 6) {
        netReport("disconnectAll: 既に切断中です (restart:%d)。\n", m_restart);
        if (!restart) {
            m_restart = false;
        }
        return false;
    }
    m_restart = restart;
    g_muWifiInterfaceTask->unkFCC_b24 = 0;
    fn_80149644((char*)lbl_805A0434);
    if (gUnk805a03d8 != 4) {
        return true;
    }
    gUnk805a03d8 = 6;
    fn_80146950(this);
    return true;
}

// BYTES: three send diagnostics survive between disconnectAll and the reconnect messages.
#pragma force_active on
char lbl_8045F320[] = "ctAnnounce: send error\n";
char lbl_8045F338[] = "ctNorticeChildInfo: send error\n";
char lbl_8045F358[] = "ctRequestAnnounce: send error\n";
#pragma force_active reset

extern "C" void fn_80146950(Network* network) {
    if (gUnk805a03d8 != 0 && OSTryLockMutex(&lbl_8049EC30) != 0) {
        lbl_805A0434->resetWatchDogTimer();
        if (lbl_805A03E8 != 0 && ipSwitch::getInstance()->m_source == 1) {
            ipSwitch::getInstance()->setSource(0);
        }
        switch (gUnk805a03d8) {
        case 2:
            if (g_NtMatchingStatus >= 5) gUnk805a03d8 = 3;
            break;
        case 4: {
            lbl_805A0434->watchTask();
            g_NtShared->task();
            if (lbl_805A03E8 == 0) {
                int pending = lbl_805A0434->unk34AC;
                lbl_805A0434->unk34AC = 0;
                if (pending != 0) {
                    netReport("再マッチングします\n");
                    network->disconnectAll(true);
                }
            }
            break;
        }
        case 6: {
            lbl_805A0434->watchTask();
            g_NtShared->task();
            if (lbl_805A03E8 == 0 && g_NtMatchingStatus == 5) {
                gUnk805a03d8 = 3;
                netReport("切断が終わりました\n");
                netMinReport("Nt:disconnected\n");
                if (network->m_restart) {
                    network->m_restart = false;
                    netReport("再接続します\n");
                    network->m_restartWait = 0x78;
                    gUnk805a03d8 = 5;
                } else {
                    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
                    unsigned char idx = Network::getMyAID();
                    if (idx == 0xFF) idx = 4;
                    task->m_aidInfos[idx].unk55 = 0;
                }
            }
            break;
        }
        case 5: {
            int v = network->m_restartWait - 1;
            network->m_restartWait = v;
            if (v <= 0) {
                netMinReport("Nt:auto restart matching\n");
                gUnk805a03d8 = 3;
                fn_800CD340(g_muWifiInterfaceTask);
            }
            break;
        }
        case 7:
            if (lbl_805A0434->isShutdowned() != 0) {
                jj_80146574::fn_80146574(network);
                gUnk805a03d8 = 0;
            }
            break;
        }
        OSUnlockMutex(&lbl_8049EC30);
    }
}

void Network::alarmCallback(Network* network) {
    if (gUnk805a03d8 != 0 && lbl_805A03E4 == 1) {
        OSResumeThread(&lbl_805A0434->unkA0);
    }
}

bool ntShutdown::returnStatus() const {
    netReport("shotdown callback was called\n");
    return true;
}
