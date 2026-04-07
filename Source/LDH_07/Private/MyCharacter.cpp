#include "MyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "MyPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"


AMyCharacter::AMyCharacter()
{
	// 캡슐 컴포넌트(루트 컴포넌트)
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>("Capsule Component");
	CapsuleComp->SetSimulatePhysics(false);
	SetRootComponent(CapsuleComp);
	
	// 스켈레탈 메시
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>("Skeletal Mesh");
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetSimulatePhysics(false);
	
	// 스프링암
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(CapsuleComp);
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bUsePawnControlRotation = false;
	
	// 카메라
	CameraComp = CreateDefaultSubobject<UCameraComponent>("Camera");
	CameraComp->SetupAttachment(SpringArm);
	CameraComp->bUsePawnControlRotation = false;
	
	
	PrimaryActorTick.bCanEverTick = false;
	
	MoveSpeed = 600.f;
	RotateSpeed = 2.f;
}

void AMyCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	const FVector2D MoveInput = Value.Get<FVector2D>();
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	
	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		FVector Direction = SpringArm->GetForwardVector().GetSafeNormal2D();
		FVector Offset = Direction * DeltaTime * MoveSpeed * MoveInput.X;
		
		AddActorWorldOffset(Offset);
	}
	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		FVector Direction = SpringArm->GetRightVector().GetSafeNormal2D();
		FVector Offset = Direction * DeltaTime * MoveSpeed * MoveInput.Y;
		
		AddActorWorldOffset(Offset);
	}
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	const FVector2D LookInput = Value.Get<FVector2D>();
	
	// 액터 같이 회전
	if (!FMath::IsNearlyZero(LookInput.X))
	{
		FRotator YawRotation(0.f, LookInput.X * RotateSpeed, 0.f);
		
		AddActorLocalRotation(YawRotation);
	}
	
	// 스프링 암만 회전
	if (!FMath::IsNearlyZero(LookInput.Y))
	{
		FRotator CurrentRotation = SpringArm->GetRelativeRotation();
		
		float Pitch = LookInput.Y * RotateSpeed;
		CurrentRotation.Pitch += Pitch;
		
		// 상하 회전은 -80 ~ 80도 제한
		CurrentRotation.Pitch = FMath::Clamp(CurrentRotation.Pitch, -80.f, 80.f);
		
		SpringArm->SetRelativeRotation(CurrentRotation);
	}
}

void AMyCharacter::StartJump(const FInputActionValue& Value)
{
}

void AMyCharacter::EndJump(const FInputActionValue& Value)
{
}

void AMyCharacter::StartSprint(const FInputActionValue& Value)
{
}

void AMyCharacter::EndSprint(const FInputActionValue& Value)
{
}

void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// Enhanced Input Component 로 변환
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput) return;
	
	AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetLocalViewingPlayerController());
	if (!PlayerController) return;
	
	if (PlayerController->MoveAction)
	{
		EnhancedInput->BindAction(PlayerController->MoveAction, ETriggerEvent::Triggered, 
			this, &AMyCharacter::Move);
	}
	if (PlayerController->LookAction)
	{
		EnhancedInput->BindAction(PlayerController->LookAction, ETriggerEvent::Triggered, 
			this, &AMyCharacter::Look);
	}
	if (PlayerController->JumpAction)
	{
		EnhancedInput->BindAction(PlayerController->JumpAction, ETriggerEvent::Triggered, 
			this, &AMyCharacter::StartJump);
		EnhancedInput->BindAction(PlayerController->JumpAction, ETriggerEvent::Completed, 
			this, &AMyCharacter::EndJump);
	}
	if (PlayerController->SprintAction)
	{
		EnhancedInput->BindAction(PlayerController->SprintAction, ETriggerEvent::Triggered, 
		this, &AMyCharacter::StartSprint);
		EnhancedInput->BindAction(PlayerController->SprintAction, ETriggerEvent::Completed, 
			this, &AMyCharacter::EndSprint);
	}
	
}

