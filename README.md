Reads PCAPS files from `input_pcaps` in OOP future proof manner, allowing to easily add more network packets and more exchanges, it uses CME as an example of MDP3 packets parser in C++, and prints analysis.

### Build and run
- Run `docker build -t feedarbitration . && docker run feedarbitration`


### Components 
- BaseParser -> MDP3Parser
- BasePacket -> MDP3Packet
- FeedArbitrator
