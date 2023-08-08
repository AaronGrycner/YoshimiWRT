//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_REDIRECT_H
#define YOSHIMIWRT_REDIRECT_H

#include "Firewall_Entry.h"

class Redirect : public Firewall_Entry {
public:
    Redirect() {
        options = {
                {"name", ""},
                {"src", ""},
                {"src_ip", ""},
                {"src_dip", ""},
                {"src_mac", ""},
                {"src_port", ""},
                {"src_dport", ""},
                {"proto", ""},
                {"dest", ""},
                {"dest_port", ""},
                {"ipset", ""},
                {"mark", ""},
                {"start_date", ""},
                {"stop_date", ""},
                {"start_time", ""},
                {"stop_time", ""},
                {"weekdays", ""},
                {"monthdays", ""},
                {"utc_time", ""},
                {"target", ""},
                {"family", ""},
                {"reflection", ""},
                {"reflection_src", ""},
                {"limit", ""},
                {"limit_burst", ""},
                {"extra", ""},
                {"enabled", ""},
                {"helper", ""}
        };
        lists = {
                {"reflection_zone", List()},
        };
    }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config redirect\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    }

};

#endif //YOSHIMIWRT_REDIRECT_H
