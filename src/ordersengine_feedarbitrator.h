#include <string>
#include <unordered_map>
#include <ordersengine_basepacket.h>
#include <stdexcept>
#include <memory>

namespace Flowtraders
{

  class FeedArbitrator
  {
    public:
      
      FeedArbitrator(const uint16_t feedPortA, const uint16_t feedPortB)
            : d_feedPortA(feedPortA), d_feedPortB(feedPortB) {}; 

      void addPacket(const std::shared_ptr<BasePacket> packet);
      void printStatistics();

      private:

        void computeStatistics();

        uint64_t getNumPackets(const uint16_t feedPort) const;
        uint64_t getNumPacketsOnlyIn(const uint16_t feedPort) const;
        uint64_t getNumPacketsFaster(const uint16_t feedPort) const;
        double   getAvgSpeedAdvantage(const uint16_t feedPort) const;

      private:  
        uint64_t numPacketsA = 0; // number of packets in A
        uint64_t numPacketsB = 0; // number of packets in B
        uint64_t numOnlyInA = 0; // number of packets only in A not in B
        uint64_t numOnlyInB = 0; // number of packets only in B not in A
        uint64_t numAFaster = 0; // number of packet when A is faster
        uint64_t numBFaster = 0; // number of packet when B is faster

        double   avgSpeedA = 0;  // average speed advantage when A is faster
        double   avgSpeedB = 0;  // average speed advantage when B is faster

        const uint16_t d_feedPortA;
        const uint16_t d_feedPortB;

        ////////////////////////////////////////////////////////////
        // Can have only first feed data and compare with second feed on the fly 
        // when adding packets,
        // but this is clearer for now and easiere to mentain
        ////////////////////////////////////////////////////////////

        std::unordered_map<uint32_t, std::shared_ptr<BasePacket>> seqNumToPacketA;
        std::unordered_map<uint32_t, std::shared_ptr<BasePacket>> seqNumToPacketB; 
  };   

  inline uint64_t FeedArbitrator::getNumPackets(const uint16_t feedPort) const 
  {
    if (feedPort == d_feedPortA)
      return numPacketsA;
    else if (feedPort == d_feedPortB)
      return numPacketsB;
    
    throw std::invalid_argument("getNumPackets: Invalid feed side " + std::to_string(feedPort));
  }

  inline uint64_t FeedArbitrator::getNumPacketsOnlyIn(const uint16_t feedPort) const 
  {
    if (feedPort == d_feedPortA)
      return numOnlyInA;
    else if (feedPort == d_feedPortB)
      return numOnlyInB;
    
    throw std::invalid_argument("getNumPacketsOnlyIn: Invalid feed side " + std::to_string(feedPort));
  }

  inline uint64_t FeedArbitrator::getNumPacketsFaster(const uint16_t feedPort) const 
  {
    if (feedPort == d_feedPortA)
      return numAFaster;
    else if (feedPort == d_feedPortB)
      return numBFaster;
    
    throw std::invalid_argument("getNumPacketsFaster: Invalid feed side " + std::to_string(feedPort));
  }

  inline double FeedArbitrator::getAvgSpeedAdvantage(const uint16_t feedPort) const
  {
    if (feedPort == d_feedPortA)
      return avgSpeedA;
    else if (feedPort == d_feedPortB)
      return avgSpeedB;
  
    throw std::invalid_argument("getAvgSpeedAdvantage: Invalid feed side " + std::to_string(feedPort));
  }
};