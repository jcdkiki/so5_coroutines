#ifndef WASTE_MANAGER_H
#define WASTE_MANAGER_H

#include <so_5/all.hpp>

class WasteManager : public so_5::agent_t {
    so_5::mbox_t toiletMbox;
    so_5::mbox_t dsMbox;
    
    bool flushing_now;

    void so_define_agent();
    void so_evt_start();

public:
    WasteManager(so_5::environment_t &env) : so_5::agent_t(env) {}
};

#endif