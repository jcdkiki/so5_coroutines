#include "WasteManager.h"
#include <spdlog/spdlog.h>

#include "../Datastore.h"
#include "../Toilet.h"

void WasteManager::so_define_agent()
{
    dsMbox = so_environment().create_mbox("datastore");
    toiletMbox = so_environment().create_mbox("toilet");
}

void WasteManager::so_evt_start()
{
    set_coroutine(so_evt_start_coro());
}

AgentCoroutine WasteManager::so_evt_start_coro()
{
    spdlog::info("WasteManager started.");

    so_5::send<MsgIsDsReady>(dsMbox);
    MsgDsReady ds = co_await async_wait<MsgDsReady>(dsMbox);
    spdlog::info("WasteManager: datastore is ready, important_thing={}", ds.important_thing);

    so_5::send<MsgIsToiletReady>(toiletMbox);
    co_await async_wait<MsgToiletReady>(toiletMbox);
    spdlog::info("WasteManager: toilet is ready");

    int waste_cnt = 0;

    while (true) {
        co_await async_wait_any(
            MakeWaitEvent<MsgPissPushed>(toiletMbox, [&](const MsgPissPushed &msg){
                spdlog::info("WasteManager recv pushed {} piss", msg.liters);
                waste_cnt += msg.liters;
            }),
            MakeWaitEvent<MsgShitPushed>(toiletMbox, [&](const MsgShitPushed &msg){
                spdlog::info("WasteManager recv pushed {} shit", msg.kilograms);
                waste_cnt += msg.kilograms;
            }),
            MakeWaitEvent<FlushToiletResponse>(toiletMbox, [&](const FlushToiletResponse &msg){
                spdlog::info("WasteManager recv flushed with power {}", msg.power);
                waste_cnt = std::max(0, waste_cnt - msg.power);
                flushing_now = false;
            })
        );

        if (waste_cnt > 20) {
            if (flushing_now) {
                spdlog::info("WasteManager too much waste ({} > 20). Already flushing", waste_cnt);
            }
            else {
                spdlog::info("WasteManager too much waste ({} > 20). Flushing", waste_cnt);
                FlushToiletRequest req;
                req.important_thing = ds.important_thing;
                req.power = waste_cnt;

                so_5::send<FlushToiletRequest>(toiletMbox, std::move(req));
                flushing_now = true;
            }
        }
        else {
            spdlog::info("WasteManager flush not needed yet ({} <= 20)", waste_cnt);
        }
    }
}