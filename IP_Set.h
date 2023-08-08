//
// Created by aaron on 8/7/23.
//

#ifndef YOSHIMIWRT_IP_SET_H
#define YOSHIMIWRT_IP_SET_H

#include "Firewall_Entry.h"

class IP_Set : public Firewall_Entry {
public:
    IP_Set() {
        options = {
                {"enabled", ""},
                {"comment", ""},
                {"name", ""},
                {"family", ""},
                {"match", ""},
                {"maxelem", ""},
                {"timeout", ""},
                {"entry", ""},
                {"loadfile", ""}
        };
    }

    std::string string() const final {
        std::string rule_string;

        rule_string += "config ipset\n";

        for (auto& option : options) {
            if (!option.second.empty()) {
                rule_string += "\toption " + option.first + " \'" + option.second + "\'\n";
            }
        }

        return rule_string;
    }
};


#endif //YOSHIMIWRT_IP_SET_H
