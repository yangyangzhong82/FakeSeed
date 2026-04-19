#include "ll/api/memory/Hook.h"
#include "Config/ConfigManager.h"
#include "mc/network/packet/StartGamePacket.h"
#include "mc/world/level/LevelSeed64.h"
#include "mc/world/level/LevelSettings.h"
#include <cstdint>
#include <limits>
#include <random>

namespace {

std::int64_t generateRandomSeed() {
    thread_local std::mt19937_64 engine{std::random_device{}()};
    std::uniform_int_distribution<std::int64_t> distribution(
        (std::numeric_limits<std::int64_t>::lowest)(),
        (std::numeric_limits<std::int64_t>::max)()
    );
    return distribution(engine);
}

} // namespace


LL_AUTO_TYPE_INSTANCE_HOOK(
    Hook8,
    HookPriority::Normal,
    StartGamePacket,
    &StartGamePacket::$write,
    void,
    ::BinaryStream& stream
) {
    auto* packet = this;
    auto& config = ConfigManager::getInstance().get();

    packet->mSettings->mSeed->mValue = config.enableRandomSeed ? generateRandomSeed() : config.seedValue;

    origin(stream);
}
