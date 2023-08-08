//
// Created by aaron on 8/6/23.
//

#ifndef YOSHIMIWRT_RULE_H
#define YOSHIMIWRT_RULE_H

#include "Firewall_Entry.h"

class Rule : public Firewall_Entry {
public:
    Rule() {
        options = {
                {"name", ""},
                {"src", ""},
                {"src_ip", ""},
                {"src_mac", ""},
                {"src_port", ""},
                {"proto", ""},
                {"dest", ""},
                {"dest_ip", ""},
                {"dest_port", ""},
                {"ipset", ""},
                {"mark", ""},
                {"start_date", ""},
                {"end_date", ""},
                {"start_time", ""},
                {"stop_time", ""},
                {"weekdays", ""},
                {"monthdays", ""},
                {"utc_time", ""},
                {"target", ""},
                {"set_mark", ""},
                {"set_xmark", ""},
                {"family", ""},
                {"limit", ""},
                {"limit_burst", ""},
                {"extra", ""},
                {"enabled", ""},
                {"device", ""},
                {"direction", ""},
                {"set_helper", ""},
                {"helper", ""}
        };

        lists = {
                {"icmp_type", List()}
        };
    }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config rule\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    }
};

#endif //YOSHIMIWRT_RULE_H
