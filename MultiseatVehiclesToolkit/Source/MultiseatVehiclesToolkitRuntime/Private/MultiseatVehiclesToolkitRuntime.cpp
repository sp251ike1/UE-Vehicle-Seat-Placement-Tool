#include "MultiseatVehiclesToolkitRuntime.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FMultiseatVehiclesToolkitRuntimeModule, MultiseatVehiclesToolkitRuntime)


void FMultiseatVehiclesToolkitRuntimeModule::StartupModule()
{
	UE_LOG(LogTemp, Warning, TEXT("Runtime module successfully loaded."));
}

void FMultiseatVehiclesToolkitRuntimeModule::ShutdownModule()
{
}
