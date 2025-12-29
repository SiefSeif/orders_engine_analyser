
#include <ordersengine_baseparser.h>
#include <memory>

namespace Flowtraders
{
    class MDP3Parser : public BaseParser
    {
        public:

            MDP3Parser(const uint32_t secondsOffset, const uint32_t nanoOffset)
                : d_metamakoSecsOffset(secondsOffset), d_metamakoNanosOffset(nanoOffset) {};
                      
            std::shared_ptr<BasePacket> parsePacket(const pcpp::Packet& packet) override;

        private:
            uint32_t d_metamakoSecsOffset;
            uint32_t d_metamakoNanosOffset;

            const uint8_t d_PADDING_FOUR = 4;
    };

};