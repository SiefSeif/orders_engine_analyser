
#include <ordersengine_mdp3parser.h>
#include <ordersengine_mdp3packet.h>
#include <stdint.h>
#include <string.h>
#include <pcapplusplus/UdpLayer.h>
#include <pcapplusplus/Packet.h>
#include <iostream>

namespace Flowtraders
{

std::shared_ptr<BasePacket> MDP3Parser::parsePacket(const pcpp::Packet& packet)
{
    pcpp::UdpLayer* udpLayer = packet.getLayerOfType<pcpp::UdpLayer>();

    const uint8_t* payload = udpLayer->getLayerPayload();
    const uint32_t payloadLen = udpLayer->getLayerPayloadSize();

    uint32_t seqNum;
    memcpy(&seqNum, payload, d_PADDING_FOUR); // seq num is first 4 bytes of payload

    const uint8_t* metaMakoTrailer = payload + payloadLen; // trailer starts at end of payload

    // PLEASE NOTE, seconds at offset mentioned in problem statement is too large than expected
    uint32_t seconds, nanoseceonds;
    memcpy(&seconds, metaMakoTrailer + d_metamakoSecsOffset, d_PADDING_FOUR); // seconds offset is 8 bytes from start of trailer 
    memcpy(&nanoseceonds, metaMakoTrailer + d_metamakoNanosOffset, d_PADDING_FOUR); // nanos offset is 12 bytes from start of trailer
    
    // little-endian order 
    seconds = le32toh(seconds);
    nanoseceonds = le32toh(nanoseceonds);

    uint64_t nanoTimestamp = ((uint64_t)(seconds) * 1000000000ULL) + (uint64_t)(nanoseceonds);

    return std::make_shared<MDP3Packet>(seqNum, nanoTimestamp, udpLayer->getSrcPort());
}

};