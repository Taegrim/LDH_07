#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "MyCharacter.h"
#include "Drone.h"
#include "EnhancedInputComponent.h"

AMyPlayerController::AMyPlayerController() : IMC_Character(nullptr), IMC_Drone(nullptr),
                                             MoveAction(nullptr), LookAction(nullptr)
{
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInput) return;
	
	if (ChangePawnAction)
	{
		EnhancedInput->BindAction(ChangePawnAction, ETriggerEvent::Started,
				this, &AMyPlayerController::ChangePawn);
	}
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// 맵에 배치된 캐릭터와 드론 찾아서 저장
	CharacterRef = Cast<APawn>(UGameplayStatics::GetActorOfClass(GetWorld(), AMyCharacter::StaticClass()));
	DroneRef = Cast<APawn>(UGameplayStatics::GetActorOfClass(GetWorld(), ADrone::StaticClass()));
	
	if (!DroneRef) return;
	if (!CharacterRef) return;
	
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer) return;
	
	UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!SubSystem) return;
	
	Possess(DroneRef);
	if (IMC_Drone)
	{
		SubSystem->AddMappingContext(IMC_Drone, 0);
	}
}

void AMyPlayerController::ChangePawn()
{
	APawn* CurrentPawn = GetPawn();
	
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer) return;
	
	UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!SubSystem) return;
	
	// 지금 드론을 조종중이고 캐릭터가 있다면
	if (CurrentPawn == DroneRef && CharacterRef)
	{
		Possess(CharacterRef);
		
		SubSystem->RemoveMappingContext(IMC_Drone);
		SubSystem->AddMappingContext(IMC_Character, 0);
	}
	else if (CurrentPawn == CharacterRef && DroneRef)
	{
		Possess(DroneRef);
		
		SubSystem->RemoveMappingContext(IMC_Character);
		SubSystem->AddMappingContext(IMC_Drone, 0);
	}
	
}
