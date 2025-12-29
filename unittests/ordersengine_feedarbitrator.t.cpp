#include <gtest/gtest.h>
#include <ordersengine_feedarbitrator.h>
#include <ordersengine_mdp3packet.h>
#include <memory>

using namespace Flowtraders;

class FeedArbitratorTest : public ::testing::Test 
{
protected:
    static constexpr uint16_t FEED_A_PORT = 14310;
    static constexpr uint16_t FEED_B_PORT = 15310;
    
    FeedArbitrator arbitrator{FEED_A_PORT, FEED_B_PORT};
};


TEST_F(FeedArbitratorTest, PacketsOnlyInA) 
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 2000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed A: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed B: 0") != std::string::npos);
}


TEST_F(FeedArbitratorTest, PacketsOnlyInB) 
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_B_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed A: 0") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed B: 1") != std::string::npos);
}

TEST_F(FeedArbitratorTest, PacketsOnlyInAAndOnlyInB) 
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(3, 3000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_B_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(4, 4000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed A: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed B: 1") != std::string::npos);
}

TEST_F(FeedArbitratorTest, PacketInBothAandB) 
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_B_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 2") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed A: 0") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed B: 0") != std::string::npos);
}

TEST_F(FeedArbitratorTest, AFasterThanB)
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 2000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets where Feed A is faster: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Average speed advantage of Feed A : 1000.000000 ns") != std::string::npos);
}


TEST_F(FeedArbitratorTest, BFasterThanA)
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 2000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets where Feed B is faster: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Average speed advantage of Feed B : 1000.000000 ns") != std::string::npos);
}

TEST_F(FeedArbitratorTest, MixedScenario)
{
    // Packet 1: A faster (100ns advantage)
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1100, FEED_B_PORT));
    
    // Packet 2: B faster (200ns advantage)
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2200, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_B_PORT));
    
    // Packet 3: Only in A
    arbitrator.addPacket(std::make_shared<MDP3Packet>(3, 3000, FEED_A_PORT));
    
    // Packet 4: Only in B
    arbitrator.addPacket(std::make_shared<MDP3Packet>(4, 4000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 3") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 3") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed A: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets only in Feed B: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets where Feed A is faster: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets where Feed B is faster: 1") != std::string::npos);
    EXPECT_TRUE(output.find("Average speed advantage of Feed A : 100.000000 ns") != std::string::npos);
    EXPECT_TRUE(output.find("Average speed advantage of Feed B : 200.000000 ns") != std::string::npos);
}

TEST_F(FeedArbitratorTest, AverageSpeedAdvantageForA)
{
    // A faster by 100ns
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1100, FEED_B_PORT));
    
    // A faster by 300ns
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(2, 2300, FEED_B_PORT));
    
    // Average should be (100 + 300) / 2 = 200
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Average speed advantage of Feed A : 200.000000 ns") != std::string::npos);
}

TEST_F(FeedArbitratorTest, InvalidFeedPort)
{
    EXPECT_THROW(
        arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, 99999)),
        std::invalid_argument
    );
}

TEST_F(FeedArbitratorTest, SameTimestamps)
{
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_A_PORT));
    arbitrator.addPacket(std::make_shared<MDP3Packet>(1, 1000, FEED_B_PORT));
    
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    // Neither should be counted as faster
    EXPECT_TRUE(output.find("Number of packets where Feed A is faster: 0") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets where Feed B is faster: 0") != std::string::npos);
}

TEST_F(FeedArbitratorTest, EmptyArbitrator)
{
    testing::internal::CaptureStdout();
    arbitrator.printStatistics();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Number of packets in Feed A: 0") != std::string::npos);
    EXPECT_TRUE(output.find("Number of packets in Feed B: 0") != std::string::npos);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}