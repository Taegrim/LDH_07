#include "MyGameMode.h"
#include "Drone.h"
#include "MyCharacter.h"
#include "MyPlayerController.h"

AMyGameMode::AMyGameMode()
{
	// DefaultPawnClass = AMyCharacter::StaticClass();
	// DefaultPawnClass = ADrone::StaticClass();
	PlayerControllerClass = AMyPlayerController::StaticClass();
}
