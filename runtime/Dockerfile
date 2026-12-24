FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates curl lld-16 wabt && ln -s /usr/bin/wasm-ld-16 /usr/local/bin/wasm-ld
RUN curl -fL --retry 3 https://github.com/anomalyco/blood/releases/download/v0.0.19/blood-0.0.19-linux-x86_64.tar.gz -o /tmp/blood.tar.gz && echo "1ed9c1a22f26a5de04901a0cd2ac4e5dc86fc74dc1151231d30cc01f88a1b9c8  /tmp/blood.tar.gz" | sha256sum -c - && mkdir -p /opt/blood && tar -xzf /tmp/blood.tar.gz -C /opt/blood
ENV PATH=/opt/blood:$PATH BLOOD_CPU=-mno-simd128 BLOOD_WASM_LD=/src/wasm-link
