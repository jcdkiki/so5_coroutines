#include <so_5/all.hpp>

#include "Datastore.h"
#include "Toilet.h"
#include "coroutine_waste_mgr/WasteManager.h"

int main()
{
    so_5::launch([](so_5::environment_t & env) {
        env.introduce_coop([](so_5::coop_t & coop) {
            coop.make_agent<Datastore>();
            coop.make_agent<Toilet>();
            coop.make_agent<WasteManager>();
        });
    });

    return 0;
}