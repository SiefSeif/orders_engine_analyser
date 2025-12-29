
#include <iostream>
#include <ordersengine_feedarbitrator.h>
#include <stdexcept>

namespace Flowtraders
{

void FeedArbitrator::addPacket(const std::shared_ptr<BasePacket> packet)
{
    const auto& feedPort = packet->getFeedPort();

    if (feedPort == d_feedPortA)
    {
        seqNumToPacketA.insert({packet->getSeqNum(), packet});
        numPacketsA++;
    }
    else if (feedPort == d_feedPortB)
    {
        seqNumToPacketB.insert({packet->getSeqNum(), packet});
        numPacketsB++;
    }
    else
    {
        throw std::invalid_argument("addPacket: Invalid feed side " + std::to_string(feedPort));
    }
}


void FeedArbitrator::computeStatistics()
{
    // Compute number of packets only in A
    for (const auto& [seqNum, packetA] : seqNumToPacketA)
    {
        if (seqNumToPacketB.find(seqNum) == seqNumToPacketB.end())
        {
            numOnlyInA++;
        }
        else
        {
            const auto& packetB = seqNumToPacketB.at(seqNum);

            if (packetA->getNanoTimestamp() < packetB->getNanoTimestamp())
            {
                numAFaster++;
                avgSpeedA += (packetB->getNanoTimestamp() - packetA->getNanoTimestamp());
            }
            else if (packetB->getNanoTimestamp() < packetA->getNanoTimestamp())
            {
                numBFaster++;
                avgSpeedB += (packetA->getNanoTimestamp() - packetB->getNanoTimestamp());
            }
        }
    }

    // Compute number of packets only in B
    for (const auto& [seqNum, packetB] : seqNumToPacketB)
        if (!seqNumToPacketA.contains(seqNum))
                numOnlyInB++;

    // Finalize average speed advantage calculations
    if (numAFaster > 0)
        avgSpeedA /= numAFaster;
    
    if (numBFaster > 0)
        avgSpeedB /= numBFaster;

}

void FeedArbitrator::printStatistics()
{
    computeStatistics();

    std::cout << "\nFeed Arbitrator Statistics:" << std::endl;
    std::cout << "--------------------------" << std::endl;
    std::cout << "Number of packets in Feed A: " << numPacketsA << std::endl;
    std::cout << "Number of packets in Feed B: " << numPacketsB << std::endl;
    std::cout << "Number of packets only in Feed A: " << numOnlyInA << std::endl;
    std::cout << "Number of packets only in Feed B: " << numOnlyInB << std::endl;
    std::cout << "Number of packets where Feed A is faster: " << numAFaster << std::endl;
    std::cout << std::fixed << "Average speed advantage of Feed A : " << avgSpeedA << " ns" << std::endl;
    std::cout << "Number of packets where Feed B is faster: " << numBFaster << std::endl;
    std::cout << std::fixed << "Average speed advantage of Feed B : " << avgSpeedB << " ns" << std::endl;
    std::cout << "--------------------------\n" << std::endl;
}

};