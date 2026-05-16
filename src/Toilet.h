#ifndef TOILET_H
#define TOILET_H

#include <so_5/all.hpp>

struct MsgIsToiletReady {};
struct MsgToiletReady {};

struct MsgPissPushed
{
    int liters;
};

struct MsgShitPushed
{
    int kilograms; 
};

struct FlushToiletRequest
{
    int important_thing;
    int power;
};

struct FlushToiletResponse
{
    int power;
};

class Toilet : public so_5::agent_t {
    so_5::mbox_t toiletMbox;
    so_5::state_t initializing { this };
    so_5::state_t idle { this };

    struct SomeInternalWork {};
    
    void so_define_agent();
    void so_evt_start();
    void evtSomeInternalWork(const SomeInternalWork&);
    void evtMsgIsToiletReadyIgnore(const MsgIsToiletReady&);
    void evtMsgIsToiletReadyRespond(const MsgIsToiletReady&);
    void evtProduceWaste(const SomeInternalWork&);
    void evtFlushToiletReqest(const FlushToiletRequest &req);

public:
    Toilet(so_5::environment_t &env) : so_5::agent_t(env) {}
};

#endif