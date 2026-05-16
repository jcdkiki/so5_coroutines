#include "Datastore.h"
#include "spdlog/spdlog.h"

void Datastore::so_define_agent()
{
    dsMbox = so_environment().create_mbox("datastore");
    so_subscribe(so_direct_mbox()).in(initializing).event(&Datastore::evtSomeInternalWork);
    so_subscribe(dsMbox).in(initializing).event(&Datastore::evtMsgIsDsReadyIgnore);
    so_subscribe(dsMbox).in(idle).event(&Datastore::evtMsgIsDsReadyRespond);
    this >>= initializing;
}

void Datastore::so_evt_start()
{
    spdlog::info("Datastore started. Doing internal work...");
    so_5::send_delayed<SomeInternalWork>(so_direct_mbox(), std::chrono::seconds(3));
}

void Datastore::evtSomeInternalWork(const SomeInternalWork&)
{
    spdlog::info("Internal datastore work done");
    so_5::send<MsgDsReady>(dsMbox, 123);
    this >>= idle;
}

void Datastore::evtMsgIsDsReadyIgnore(const MsgIsDsReady&)
{
    spdlog::info("Datastore recv MsgIsDsReady. Ignoring");
}

void Datastore::evtMsgIsDsReadyRespond(const MsgIsDsReady&)
{
    spdlog::info("Datastore recv MsgIsDsReady. Sending response");
    so_5::send<MsgDsReady>(dsMbox, 123);
}