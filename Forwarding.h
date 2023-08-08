//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_FORWARDING_H
#define YOSHIMIWRT_FORWARDING_H

#include "Firewall_Entry.h"

class Forwarding : public Firewall_Entry {
public:
    Forwarding() {
        options = {
                {"name", ""},
                {"src", ""},
                {"dest", ""},
                {"family", ""},
                {"enabled", ""},
                {"ipset", ""}
            };
        }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config forwarding\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    }
};


#endif //YOSHIMIWRT_FORWARDING_H
