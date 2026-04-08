#include "Drone.h"
#include "EnhancedInputComponent.h"
#include "MyPlayerController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "DrawDebugHelpers.h"

ADrone::ADrone()
{
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>("Capsule Component");
	CapsuleComp->SetSimulatePhysics(false);
	SetRootComponent(CapsuleComp);
	
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>("Skeletal Mesh");
	SkeletalMeshComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->SetupAttachment(CapsuleComp);
	
	CameraComp = CreateDefaultSubobject<UCameraComponent>("Camera");
	CameraComp->bUsePawnControlRotation = false;
	CameraComp->SetupAttachment(SpringArm);
	
	PrimaryActorTick.bCanEverTick = true;
	
	Velocity = FVector::ZeroVector;
	RotateSpeed = 1.8f;
	bIsFlight = false;
	
	// 리플렉션 변수 초기값
	Gravity = 980.f;
	Acceleration = 4000.f;
	ClimbAcceleration = 2000.f;
	DescendAcceleration = 1000.f;
	MaxSpeed = 1500.f;
	MaxZSpeed = 1500.f;
	AirSpeedMultiplier = 1.f;
	GroundFriction = 5.f;
	AirFriction = 3.f;
}


void ADrone::Move(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	const FVector2D MoveInput = Value.Get<FVector2D>();
	float DeltaSeconds = GetWorld()->GetDeltaSeconds();
	
	// 기체를 기준으로 한 Forward, Right에 Input을 곱해서 방향 구하기 
	FVector Direction = (GetActorForwardVector() * MoveInput.X) + (GetActorRightVector() * MoveInput.Y);
	
	// 공중 상태면 배율 적용
	float CurrentAcceleration = bIsFlight ? (Acceleration * AirSpeedMultiplier) : Acceleration;
	
	// 현재 속도에 이동하려는 방향으로 값 더해주기, 속도 = 가속도 * 시간
	Velocity += Direction * CurrentAcceleration * DeltaSeconds;
}

void ADrone::Look(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	const FVector2D LookInput = Value.Get<FVector2D>();
	
	if (!FMath::IsNearlyZero(LookInput.X))
	{
		FRotator YawRotation(0.f, LookInput.X * RotateSpeed, 0.f);
		AddActorLocalRotation(YawRotation);
	}
	if (!FMath::IsNearlyZero(LookInput.Y))
	{
		FRotator PitchRotation(LookInput.Y * RotateSpeed, 0.f, 0.f);
		AddActorLocalRotation(PitchRotation);
	}
}

void ADrone::Roll(const FInputActionValue& Value)
{
	if (!Controller) return;
	
	float RollInput = Value.Get<float>();
	float DeltaSeconds = GetWorld()->GetDeltaSeconds();
	
	if (!FMath::IsNearlyZero(RollInput))
	{
		FRotator RollRotation(0.f, 0.f, RollInput * RotateSpeed * DeltaSeconds * 50.f);
		AddActorLocalRotation(RollRotation);
	}
}

void ADrone::Climb(const FInputActionValue& Value)
{
	bool bIsClimb = Value.Get<bool>();
	if (bIsClimb)
	{
		float DeltaSeconds = GetWorld()->GetDeltaSeconds();
		FVector Up = GetActorUpVector();
		Velocity += Up * ClimbAcceleration * DeltaSeconds;
	}
}

void ADrone::Descend(const FInputActionValue& Value)
{
	bool bIsDescend = Value.Get<bool>();
	if (bIsDescend)
	{
		float DeltaSeconds = GetWorld()->GetDeltaSeconds();
		FVector Up = GetActorUpVector();
		Velocity -= Up * ClimbAcceleration * DeltaSeconds;
	}
}

void ADrone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	// 지면 충돌 감지
	FVector Center = GetActorLocation();
	float Height = CapsuleComp->GetScaledCapsuleHalfHeight() + 10.f;
	FVector Bottom = Center - FVector(0.f, 0.f, Height);
	
	FHitResult Hit;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);	// 레이저가 자기자신은 무시하도록 처리
	
	// LineTrace, Visible채널과 충돌 검사 
	bool bIsHit = GetWorld()->LineTraceSingleByChannel(Hit, Center, Bottom,
		ECC_Visibility, CollisionParams);
	
	// 비행 상태 제어
	if (bIsHit)	// LineTrace = True -> 땅에 충돌
	{
		bIsFlight = false;
		// 바닥을 뚫지 않게 속도 0으로 조절
		if (Velocity.Z < 0.f)
		{
			Velocity.Z = 0.f;			
		}
	}
	else
	{
		bIsFlight = true;
	}
	
		
	// 마찰력 처리
	// 현재 속도와 Zero벡터까지 보간하여 감소 처리, 마지막 인자값으로 정도 조절
	float CurrentFriction = bIsFlight ? AirFriction : GroundFriction;
	Velocity = FMath::VInterpTo(Velocity, FVector::ZeroVector,
		DeltaSeconds, CurrentFriction);
	
	
	// 속도 제어
	// GetClampedToMaxSize 를 사용하면 방향은 그대로에 한계치만큼만 깎아내기 가능
	float CurrentMaxSpeed = bIsFlight ? (MaxSpeed * AirSpeedMultiplier) : MaxSpeed;
	Velocity = Velocity.GetClampedToMaxSize(CurrentMaxSpeed);
	
	
	// 중력 적용
	if (bIsFlight)
	{
		Velocity.Z -= Gravity * DeltaSeconds;
	}
	
	
	// 실제 이동할 위치는 속도에 frame 시간 곱해서 구하기
	FVector Offset = Velocity * DeltaSeconds;
	
	AddActorWorldOffset(Offset, true);
}

void ADrone::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput) return;
	
	AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetLocalViewingPlayerController());
	if (!PlayerController) return;
	
	if (PlayerController->MoveAction)
	{
		EnhancedInput->BindAction(PlayerController->MoveAction, ETriggerEvent::Triggered, this, &ADrone::Move);
	}
	if (PlayerController->LookAction)
	{
		EnhancedInput->BindAction(PlayerController->LookAction, ETriggerEvent::Triggered, this, &ADrone::Look);
	}
	if (PlayerController->RollAction)
	{
		EnhancedInput->BindAction(PlayerController->RollAction, ETriggerEvent::Triggered, this, &ADrone::Roll);
	}
	if (PlayerController->ClimbAction)
	{
		EnhancedInput->BindAction(PlayerController->ClimbAction, ETriggerEvent::Triggered, this, &ADrone::Climb);
	}
	if (PlayerController->DescendAction)
	{
		EnhancedInput->BindAction(PlayerController->DescendAction, ETriggerEvent::Triggered, this, &ADrone::Descend);
	}
	
}

