#include <ordersengine_basepacket.h>

namespace Flowtraders
{
    class MDP3Packet : public BasePacket
    {
    public:
        MDP3Packet(uint32_t seqNum, uint64_t nanoTimestamp, uint16_t feedPort)
            : d_seqNum(seqNum), d_nanoTimestamp(nanoTimestamp), d_feedPort(feedPort) {}

        uint32_t getSeqNum() const override { return d_seqNum; }
        uint64_t getNanoTimestamp() const override { return d_nanoTimestamp; }
        uint16_t getFeedPort() const override { return d_feedPort; }

        private:
            uint32_t d_seqNum;
            uint64_t d_nanoTimestamp;
            uint16_t d_feedPort;
    };
}