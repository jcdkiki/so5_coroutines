#include "WasteManager.h"
#include <spdlog/spdlog.h>

void WasteManager::so_define_agent()
{
    dsMbox = so_environment().create_mbox("datastore");
    toiletMbox = so_environment().create_mbox("toilet");

    so_subscribe(dsMbox).in(waitDs).event(&WasteManager::evtDsReady);
    so_subscribe(toiletMbox).in(waitToilet).event(&WasteManager::evtToiletReady);
    so_subscribe(toiletMbox).in(idle).event(&WasteManager::evtPissPushed);
    so_subscribe(toiletMbox).in(idle).event(&WasteManager::evtShitPushed);
    so_subscribe(toiletMbox).in(idle).event(&WasteManager::evtFlushToiletResponse);
    this >>= waitDs;
}

void WasteManager::so_evt_start()
{
    spdlog::info("WasteManager started.");
    so_5::send<MsgIsDsReady>(dsMbox);
}

void WasteManager::evtDsReady(const MsgDsReady &msg)
{
    spdlog::info("WasteManager evtDsReady");
    important_thing = msg.important_thing;
    so_5::send<MsgIsToiletReady>(toiletMbox);
    this >>= waitToilet;
}

void WasteManager::evtToiletReady(const MsgToiletReady &msg)
{
    spdlog::info("WasteManager evtToiletReady");
    this >>= idle;
}

void WasteManager::evtPissPushed(const MsgPissPushed &msg)
{
    spdlog::info("WasteManager recv pushed {} piss", msg.liters);
    waste_cnt += msg.liters;
    FlushIfNeeded();
}

void WasteManager::evtShitPushed(const MsgShitPushed &msg)
{
    spdlog::info("WasteManager recv pushed {} shit", msg.kilograms);
    waste_cnt += msg.kilograms;
    FlushIfNeeded();
}

void WasteManager::FlushIfNeeded()
{
    if (waste_cnt > 20) {
        if (flushing_now) {
            spdlog::info("WasteManager too much waste ({} > 20). Already flushing", waste_cnt);
            return;
        }
        else {
            spdlog::info("WasteManager too much waste ({} > 20). Flushing", waste_cnt);
            FlushToiletRequest req;
            req.important_thing = important_thing;
            req.power = waste_cnt;
            
            so_5::send<FlushToiletRequest>(toiletMbox, std::move(req));
            flushing_now = true;
        }
    }
    else {
        spdlog::info("WasteManager flush not needed yet ({} <= 20)", waste_cnt);
    }
}

void WasteManager::evtFlushToiletResponse(const FlushToiletResponse &msg)
{
    spdlog::info("WasteManager recv flushed with power {}", msg.power);
    waste_cnt = std::max(0, waste_cnt - msg.power);
    flushing_now = false;
    FlushIfNeeded();
}