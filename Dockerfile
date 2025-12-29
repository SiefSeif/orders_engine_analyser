FROM ubuntu:25.10

# Install build dependencies
RUN apt-get update && apt-get install -y \
    git \
    cmake \
    g++ \
    libpcap-dev \
    autoconf \
    automake \
    libtool \
    pkg-config \
    ca-certificates \
    xz-utils \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

# Install PcapPlusPlus from source (correct repo)
WORKDIR /tmp
RUN git clone https://github.com/seladb/PcapPlusPlus.git && \
    cd PcapPlusPlus && \
    cmake -S . -B build && \
    cmake --build build -j$(nproc) && \
    cmake --install build && \
    ldconfig && \
    cd .. && rm -rf PcapPlusPlus

WORKDIR /app
COPY . .

RUN mkdir -p build && cd build && cmake .. && make


CMD ./build/feedarbitrator.t.tsk && echo "\n\n Running Feed Arbitrator \n" && ./build/feedarbitration.tsk /app/input_pcaps
