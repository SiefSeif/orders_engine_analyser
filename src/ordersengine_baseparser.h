
#include <stdint.h>
#include <ordersengine_basepacket.h>
#include <pcapplusplus/Packet.h>
#include <memory>

namespace Flowtraders
{
    class BaseParser
    {
        public: 
            virtual ~BaseParser() = default;

            virtual std::shared_ptr<BasePacket> parsePacket(const pcpp::Packet& packet) = 0;
    };
}