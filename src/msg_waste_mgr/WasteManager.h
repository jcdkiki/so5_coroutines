#ifndef WASTE_MANAGER_H
#define WASTE_MANAGER_H

#include <so_5/all.hpp>

#include "../Datastore.h"
#include "../Toilet.h"

class WasteManager : public so_5::agent_t {
    so_5::mbox_t toiletMbox;
    so_5::mbox_t dsMbox;
    
    void so_define_agent();
    void so_evt_start();

    int important_thing;
    int waste_cnt;
    bool flushing_now;

    so_5::state_t waitDs { this };
    so_5::state_t waitToilet { this };
    so_5::state_t idle { this };

public:
    WasteManager(so_5::environment_t &env) : so_5::agent_t(env) {}

    void evtDsReady(const MsgDsReady &msg);
    void evtToiletReady(const MsgToiletReady &msg);
    void evtPissPushed(const MsgPissPushed &msg);
    void evtShitPushed(const MsgShitPushed &msg);
    void evtFlushToiletResponse(const FlushToiletResponse &msg);
    void FlushIfNeeded();
};

#endif