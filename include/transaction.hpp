#ifndef NAIVE_TX_H
#define NAIVE_TX_H

#include "accounts.hpp"
#include <format>
#include <string>

namespace naivecoin {
inline namespace v1 {
    struct Transaction {
        Address from;
        Address to;
        int value;
        Address miner;

        inline std::string repr() const {
            return std::format("{}{}{}", this->from.value, this->to.value, this->value);
        }
    };
}}


#endif // !dd

