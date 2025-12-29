
// #include <ordersengine_baseparser.h>
#include <iostream>
#include <filesystem>
#include <ordersengine_mdp3parser.h>
#include <ordersengine_mdp3packet.h>
#include <ordersengine_feedarbitrator.h>

#include <pcapplusplus/PcapFileDevice.h>
#include <pcapplusplus/RawPacket.h>
#include <pcapplusplus/UdpLayer.h>
#include <pcapplusplus/Packet.h>
#include <pcapplusplus/PayloadLayer.h>

#include <SimpleIni.h>

using namespace std::filesystem;
using namespace Flowtraders;

const char* iniFile = "feed.ini";

int main(int argc, char* argv[])
{
    // READ INI FILE
	CSimpleIniA ini;
	ini.SetUnicode();
	SI_Error rc = ini.LoadFile(iniFile);
    if (rc < 0)
    {
        std::cerr << "Could not load ini file feed.ini" << std::endl;
        return 1;
    }
    // PORTS
	const uint16_t feedAPort = std::atoi(ini.GetValue("PORTS", "port_a"));
	const uint16_t feedBPort = std::atoi(ini.GetValue("PORTS", "port_b"));
    // MDP3OFFSET
    const uint8_t seqNumPayloadOffset = std::atoi(ini.GetValue("MDP3OFFSET", "payload_sequene_num_offset"));
	const uint8_t metamakoSecOffset   = std::atoi(ini.GetValue("MDP3OFFSET", "metamako_trailer_timestamp_seconds_offset"));
	const uint8_t metamakoNanosOffset = std::atoi(ini.GetValue("MDP3OFFSET", "metamako_trailer_timestamp_nanoseconds_offset"));

    // READ ARGS
    if (argc < 2)
    {
        std::cerr << "Argument missing: pcap files directory path" << std::endl;
        return 1;
    }
    const std::string pcapDirPath = argv[1];
    

    // initiate feed arbitrator 
    FeedArbitrator feedArbitrator(feedAPort, feedBPort);
    // initiate packet parser 
    Flowtraders::MDP3Parser baseParser(metamakoSecOffset, metamakoNanosOffset);

    // read pcap files
    for (const auto& filePath : directory_iterator(pcapDirPath))
    {
        const std::string& filePathString = filePath.path().string();

        pcpp::PcapFileReaderDevice pcapReader(filePathString);
        try 
        {
            pcapReader.open();
        }
        catch(...) 
        {
            std::cerr << "Could not open pcap file: " << filePathString << std::endl;
            continue;
        }

        pcpp::RawPacket rawPacket; // raw packet object

        while (pcapReader.getNextPacket(rawPacket)) 
        {
            pcpp::Packet packet(&rawPacket);

            std::shared_ptr<BasePacket> basepacket = baseParser.parsePacket(pcpp::Packet(&rawPacket));
            feedArbitrator.addPacket(basepacket);
        }
    }

    feedArbitrator.printStatistics();

    return 0;
};