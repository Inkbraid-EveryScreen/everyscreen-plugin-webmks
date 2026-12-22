// everyscreen-vmware: the console of a VM on VMware ESXi or vCenter Server as an
// EveryScreen tab. See README.md.

#include "everyscreen/plugin.h"
#include "vmware/session.h"
#include "vmware/target.h"

int main() {
    everyscreen::Info info{"VMWARE", "VMware console", PLUGIN_VERSION, {"password", "cursor"}, 1, 1};
    return everyscreen::run(info, [](everyscreen::Host& host, const everyscreen::Connect& c) -> std::unique_ptr<everyscreen::Session> {
        std::string error;
        auto target = vmware::parse_target(c.address, c.username, error);
        if (!target) host.finish(everyscreen::State::failed, error);
        if (c.password.empty()) host.finish(everyscreen::State::auth_failed, "A password is needed.");
        return std::make_unique<vmware::VmwareSession>(host, std::move(*target), c.password);
    });
}
