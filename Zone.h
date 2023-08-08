//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_ZONE_H
#define YOSHIMIWRT_ZONE_H

#include "Firewall_Entry.h"

class Zone :public Firewall_Entry {
public:
    Zone() {
        options = {
                {"name", ""},
                {"masq", ""},
                {"masq6", ""},
                {"masq_allow_invalid", ""},
                {"mtu_fix", ""},
                {"input", ""},
                {"forward", ""},
                {"output", ""},
                {"family", ""},
                {"log", ""},
                {"log_limit", ""},
                {"extra", ""},
                {"extra_src", ""},
                {"extra_dest", ""},
                {"custom_chains", ""},
                {"enabled", ""},
                {"auto_helper", ""},
                {"helper", ""}
        };

        lists = {
                {"subnet", List()},
                {"device", List()},
                {"masq_dest", List()},
                {"masq_src", List()}
        };
    }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config zone\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    }

};


#endif //YOSHIMIWRT_ZONE_H
