#ifndef ORDERSENGINE_BASEPACKET_H
#define ORDERSENGINE_BASEPACKET_H

#include <stdint.h>

namespace Flowtraders
{
    class BasePacket 
    {
        public:
            virtual ~BasePacket() = default;

            virtual uint32_t getSeqNum() const = 0;
            virtual uint64_t getNanoTimestamp() const = 0;
            virtual uint16_t getFeedPort() const = 0;
    };
};

#endif 