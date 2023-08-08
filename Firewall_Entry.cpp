//
// Created by aaron on 8/7/23.
//

#include "Firewall_Entry.h"

std::string Firewall_Entry::string() const {
    std::string rule_string;

    for (auto& option : options) {
        if (!option.second.empty()) {
            rule_string += "\toption " + option.first + "\'" + option.second + "\'\n";
        }
    }

    return rule_string;
}

bool Firewall_Entry::operator==(const Firewall_Entry &other) const {
    return this->string() == other.string();
}

bool Firewall_Entry::operator!=(const Firewall_Entry &other) const {
    return this->string() != other.string();
}