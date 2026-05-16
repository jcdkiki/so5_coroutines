#ifndef DATASTORE_H
#define DATASTORE_H

#include <so_5/all.hpp>

struct MsgIsDsReady {};

struct MsgDsReady
{
    int important_thing;
};

class Datastore : public so_5::agent_t {
    so_5::mbox_t dsMbox;
    so_5::state_t initializing { this };
    so_5::state_t idle { this };

    struct SomeInternalWork {};
    
    void so_define_agent();
    void so_evt_start();
    void evtSomeInternalWork(const SomeInternalWork&);
    void evtMsgIsDsReadyIgnore(const MsgIsDsReady&);
    void evtMsgIsDsReadyRespond(const MsgIsDsReady&);

public:
    Datastore(so_5::environment_t &env) : so_5::agent_t(env) {}
};

#endif