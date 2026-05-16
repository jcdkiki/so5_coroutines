#include "Toilet.h"
#include "spdlog/spdlog.h"
#include <math.h>

void Toilet::so_define_agent()
{
    toiletMbox = so_environment().create_mbox("toilet");
    so_subscribe(so_direct_mbox()).in(initializing).event(&Toilet::evtSomeInternalWork);
    so_subscribe(toiletMbox).in(initializing).event(&Toilet::evtMsgIsToiletReadyIgnore);
    so_subscribe(toiletMbox).in(idle).event(&Toilet::evtMsgIsToiletReadyRespond);
    so_subscribe(toiletMbox).in(idle).event(&Toilet::evtFlushToiletReqest);
    so_subscribe(so_direct_mbox()).in(idle).event(&Toilet::evtProduceWaste);

    this >>= initializing;
}

void Toilet::so_evt_start()
{
    spdlog::info("Toilet started. Doing internal work...");
    so_5::send_delayed<SomeInternalWork>(so_direct_mbox(), std::chrono::seconds(2));
}

void Toilet::evtSomeInternalWork(const SomeInternalWork&)
{
    spdlog::info("Internal toilet work done");
    so_5::send<MsgToiletReady>(toiletMbox);
    this >>= idle;

    so_5::send_delayed<SomeInternalWork>(so_direct_mbox(), std::chrono::seconds(1));
}

void Toilet::evtMsgIsToiletReadyIgnore(const MsgIsToiletReady&)
{
    spdlog::info("Toilet recv MsgIsToiletReady. Ignoring");
}

void Toilet::evtMsgIsToiletReadyRespond(const MsgIsToiletReady&)
{
    spdlog::info("Toilet recv MsgIsToiletReady. Sending response");
    so_5::send<MsgToiletReady>(toiletMbox);
}

void Toilet::evtProduceWaste(const SomeInternalWork&)
{
    int amount = rand() % 10 + 1;

    if (rand() % 2) {
        spdlog::info("Toilet {} shit pushed", amount);
        so_5::send<MsgShitPushed>(toiletMbox, amount);
    }
    else {
        spdlog::info("Toilet {} piss pushed", amount);
        so_5::send<MsgPissPushed>(toiletMbox, amount);
    }

    so_5::send_delayed<SomeInternalWork>(so_direct_mbox(), std::chrono::seconds(1));
}

void Toilet::evtFlushToiletReqest(const FlushToiletRequest &req)
{
    FlushToiletResponse resp;
    resp.power = req.power - 5 + rand()%11;
    
    spdlog::info("Toilet flushing. Important_thing={}, Wanted power={}, but got power={}...", req.important_thing, req.power, resp.power);
    
    so_5::send_delayed<FlushToiletResponse>(toiletMbox, std::chrono::seconds(2), std::move(resp));
}