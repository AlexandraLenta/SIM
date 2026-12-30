#pragma once
#include <PxPhysicsAPI.h>

enum class GameResult { None, Victory, Defeat };

struct GameContext {
    physx::PxPhysics* physics = nullptr;
    physx::PxCpuDispatcher* dispatcher = nullptr;
    physx::PxMaterial* material = nullptr;
    GameResult result = GameResult::None;
};

inline GameContext& ctx() { 
    static GameContext c;  // crea una instancia para el programa entero
    return c;
}
