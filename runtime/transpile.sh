set -eu
wasm2c app.wasm -o app.c
cp /usr/include/wasm-rt.h .
# WABT 1.0.32 stores Wasm bytes reversed on big-endian targets.
sed -e 's/mem->data + d, val/mem->data + mem->size - d - n, val/' \
 -e 's/dest->data + dest_addr, src->data + src_addr/dest->data + dest->size - dest_addr - n, src->data + src->size - src_addr - n/' app.c > native.c
