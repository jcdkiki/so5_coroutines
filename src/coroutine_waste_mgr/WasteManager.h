#ifndef WASTE_MANAGER_H
#define WASTE_MANAGER_H

#include "../Coroutine.h"

class WasteManager : public CoroutinedAgent {
    so_5::mbox_t toiletMbox;
    so_5::mbox_t dsMbox;

    bool flushing_now;

    void so_define_agent();
    void so_evt_start();
    AgentCoroutine so_evt_start_coro();

public:
    WasteManager(so_5::environment_t &env) : CoroutinedAgent(env), flushing_now(false) {}
};

#endif