#if defined(_DEBUG) && defined(NDEBUG)
#pragma message("⚠️ ¡ALERTA! Ambas macros (_DEBUG y NDEBUG) están definidas a la vez.")
#elif defined(_DEBUG)
#pragma message("ℹ️ Solo _DEBUG está definida.")
#elif defined(NDEBUG)
#pragma message("ℹ️ Solo NDEBUG está definida.")
#else
#pragma message("⚠️ ¡ALERTA! Ninguna macro está definida.")
#endif


#include <ctype.h>

#include <PxPhysicsAPI.h>
#include <vector>

#include "core.hpp"
#include "RenderUtils.hpp"
#include "callbacks.hpp"

#include <iostream>
// Para las escenas del curso, se incluyen los headers de las prácticas y la escena vacía
#include "SceneManager.h"
#include "MainMenuScene.h"
#include "IntroScene.h"
#include "GameScene.h"
#include "Render/Image.h"

#include <foundation/PxSimpleTypes.h>
#include <PxPhysicsVersion.h> // <- Macros for PhysX version checking

#include "GameContext.h"

#define PVD_HOST "127.0.0.1" // IP localhost for PVD connection


std::string display_text = "";


using namespace physx;

PxDefaultAllocator		gAllocator;
PxDefaultErrorCallback	gErrorCallback;

PxFoundation*			gFoundation = NULL;
PxPhysics*				gPhysics	= NULL;


PxMaterial*				gMaterial	= NULL;

PxPvd*                  gPvd        = NULL;

PxDefaultCpuDispatcher*	gDispatcher = NULL;

ContactReportCallback gContactReportCallback;

// Global variables for physics timing. We use a fixed timestep for physics simulation, and accumulate time to determine when to step the physics simulation.
double gPhysicsTimeAccumulator = 0.0;
const double gFixedTimestep = 1.0 / 60.0;

void initPhysics(bool interactive)
{
	PX_UNUSED(interactive);

	gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);

	if (!gFoundation)
	{
		std::cerr << "PxCreateFoundation failed!" << std::endl;
		exit(1);
	}

	gPvd = PxCreatePvd(*gFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	
	if(transport){
		gPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	}
	
	// CREAR FÍSICAS, MATERIALES, DISPATCHER
	gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(),true,gPvd);

	if (!gPhysics)
	{
		std::cerr << "PxCreatePhysics failed!" << std::endl;
		exit(1);
	}

	PxInitExtensions(*gPhysics, gPvd);

	gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

	gDispatcher = PxDefaultCpuDispatcherCreate(2);


	// asignarlas al contexto
	ctx().physics = gPhysics;
	ctx().dispatcher = gDispatcher;
	ctx().material = gMaterial;
	
	for (auto path : INTRO_IMAGE_FILES) {
		loadOrGetImage(path);
	}

	// Registrar las prácticas/escenas del curso
	SceneManager::instance().registerScene<MainMenuScene>("MainMenu");
	SceneManager::instance().registerScene<IntroScene>("Intro");
	SceneManager::instance().registerScene<GameScene>("Game");
	
	// Cargar la escena inicial
	SceneManager::instance().changeScene("MainMenu");
}


// Function to configure what happens in each step of physics
// interactive: true if the game is rendering, false if it offline
void stepPhysics(bool interactive, double t)
{
	PX_UNUSED(interactive);

	// Accumulate time and step the physics simulation in fixed timesteps
	gPhysicsTimeAccumulator += t;

	// Step the physics simulation in fixed timesteps
	// This loop allows for multiple physics steps if the accumulated time exceeds the fixed timestep
	while (gPhysicsTimeAccumulator >= gFixedTimestep)
	{
		SceneManager::instance().update(gFixedTimestep);
		gPhysicsTimeAccumulator -= gFixedTimestep;
	}
}


// Add custom code to the begining of the function
void cleanupPhysics(bool interactive)
{
	PX_UNUSED(interactive);
	
	SceneManager::instance().shutdown();

	// Clean dispatcher first to avoid memory leaks
	if (gDispatcher) {
		gDispatcher->release();
		gDispatcher = nullptr;
	}
	
	//Clean extensions before releasing physics
	PxCloseExtensions();
	
	// Clean material and physics
	if (gMaterial) {
		gMaterial->release();
		gMaterial = nullptr;
	}
	if (gPhysics) {
		gPhysics->release();
		gPhysics = nullptr;
	}

	// Clean PVD and transport
	if (gPvd) {
		PxPvdTransport* transport = gPvd->getTransport();
		gPvd->release();
		gPvd = nullptr;
		if (transport) {
			transport->release();
		}
	}

	// Clean foundation
	if (gFoundation) {
		gFoundation->release();
		gFoundation = nullptr;
	}
}

// Function called when a key is pressed
void keyPress(unsigned char key, const PxTransform& camera)
{
	PX_UNUSED(camera);

	SceneManager::instance().keyPress(key, camera);
}

void onCollision(physx::PxActor* actor1, physx::PxActor* actor2)
{
	PX_UNUSED(actor1);
	PX_UNUSED(actor2);
}


int main(int, const char*const*)
{
#ifndef OFFLINE_EXECUTION 
	extern void renderLoop();
	renderLoop();
#else
	static const PxU32 frameCount = 100;
	initPhysics(false);
	for(PxU32 i=0; i<frameCount; i++)
		stepPhysics(false);
	cleanupPhysics(false);
#endif

	return 0;
}