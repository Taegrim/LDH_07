#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Drone.generated.h"

class UCapsuleComponent;
class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class LDH_07_API ADrone : public APawn
{
	GENERATED_BODY()

public:
	ADrone();

protected:
	// 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* SkeletalMeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComp;
	
	// 입력 처리 함수
	UFUNCTION()
	void Move(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void Roll(const FInputActionValue& Value);
	UFUNCTION()
	void Climb(const FInputActionValue& Value);
	UFUNCTION()
	void Descend(const FInputActionValue& Value);
	
	// 이동관련 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float Gravity;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float Acceleration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float ClimbAcceleration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float DescendAcceleration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxZSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float AirSpeedMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float GroundFriction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float AirFriction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsFlight;
	
	
	virtual void Tick(float DeltaTime) override;
	
	// 입력 바인딩 처리
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
private:
	float RotateSpeed;
	FVector Velocity;
};
