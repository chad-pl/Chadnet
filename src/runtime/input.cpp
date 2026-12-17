#include "chad/runtime/input.h"

#include "chad/runtime/io.h"
#include "chad/runtime/utf8.h"

#include <optional>

namespace chad {

std::optional<std::int64_t> readCodePoint(Io& io) {
    const int firstByte = io.readByte();
    if (firstByte < 0) return std::nullopt;

    const std::size_t byteCount = utf8::charByteCount(static_cast<unsigned char>(firstByte));
    if (byteCount <= 1) return firstByte;

    std::int64_t codePoint = utf8::firstByteBits(static_cast<unsigned char>(firstByte), byteCount);
    for (std::size_t i = 1; i < byteCount; ++i) {
        const int nextByte = io.readByte();
        if (nextByte < 0 || !utf8::isContinuationByte(static_cast<unsigned char>(nextByte))) {
            return firstByte;
        }
        codePoint = (codePoint << 6) | (nextByte & 0x3F);
    }

    return codePoint;
}

}