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
	SkeletalMeshComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	
	// 스프링암
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->SetupAttachment(CapsuleComp);
	
	// 카메라
	CameraComp = CreateDefaultSubobject<UCameraComponent>("Camera");
	CameraComp->bUsePawnControlRotation = false;
	CameraComp->SetupAttachment(SpringArm);
	
	
	PrimaryActorTick.bCanEverTick = true;
	
	Velocity = FVector::ZeroVector;
	RotateSpeed = 2.f;
	GroundSpeed = 0.f;
	
	// 리플렉션 변수 초기화
	Acceleration = 2000.f;
	Friction = 10.f;
	MaxSpeed = 600.f;
}

void AMyCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	const FVector2D MoveInput = Value.Get<FVector2D>();
	float DeltaSeconds = GetWorld()->GetDeltaSeconds();
	
	// 카메라 기준으로 forward, right 구하기
	FVector Forward = SpringArm->GetForwardVector().GetSafeNormal2D();
	FVector Right = SpringArm->GetRightVector().GetSafeNormal2D();
	
	// Input을 곱해서 방향 구하기 
	FVector Direction = (Forward * MoveInput.X) + (Right * MoveInput.Y);

	// 현재 속도에 이동하려는 방향으로 값 더해주기
	Velocity += Direction * Acceleration * DeltaSeconds;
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

void AMyCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	Velocity = FMath::VInterpTo(Velocity, FVector::ZeroVector, DeltaSeconds, Friction);
	Velocity = Velocity.GetClampedToMaxSize(MaxSpeed);
	
	// z값 제외한 XY 속도 구하기, 애니메이션 용
	GroundSpeed = Velocity.Size2D();
	
	FVector Offset = Velocity * DeltaSeconds;
	AddActorWorldOffset(Offset, true);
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
	
}

