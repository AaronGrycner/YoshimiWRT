//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_DEFAULTS_H
#define YOSHIMIWRT_DEFAULTS_H

#include "Firewall_Entry.h"

class Defaults : public Firewall_Entry {
public:
    Defaults() {
        options = {
                {"input", ""},
                {"output", ""},
                {"forward", ""},
                {"custom_chains", ""},
                {"drop_invalid", ""},
                {"synflood", ""},
                {"synflood_protect", ""},
                {"synflood_rate", ""},
                {"synflood_burst", ""},
                {"tcp_ecn", ""},
                {"tcp_syncookies", ""},
                {"tcp_window_scaling", ""},
                {"accept_redirects", ""},
                {"accept_source_route", ""},
                {"disable_ipv6", ""},
                {"flow_offloading", ""},
                {"flow_offloading_hw", ""},
                {"tcp_reject_code", ""},
                {"any_reject_code", ""},
                {"auto_helper", ""},
                {"auto_includes", ""}
        };
    }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config defaults\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    };
};


#endif //YOSHIMIWRT_DEFAULTS_H
