#ifndef NAIVE_TX_H
#define NAIVE_TX_H

#include <format>
#include <string>

namespace naivecoin {
inline namespace v1 {
    struct Transaction {
        std::string sender;
        std::string recipient;
        int value;

        inline std::string repr() const {
            return std::format("{}{}{}", this->sender, this->recipient, this->value);
        }
    };
}}


#endif // !dd

