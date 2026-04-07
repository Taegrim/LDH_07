#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"

AMyPlayerController::AMyPlayerController() : IMC_Character(nullptr), IMC_UI(nullptr),
	MoveAction(nullptr), LookAction(nullptr), JumpAction(nullptr), SprintAction(nullptr)
{
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer) return;
	
	UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!SubSystem) return;
	
	if (IMC_Character)
	{
		SubSystem->AddMappingContext(IMC_Character, 0);
	}
}
