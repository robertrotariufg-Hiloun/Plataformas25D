
#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h" //<-- Incluye todo lo de camera/cameracomponent
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "MyCharacterC.generated.h"


//class UCameraComponent; <-- Referencia blanda solo incluye ese componente
class UInputMappingContext;
class UInputAction;
class UCameraComponent;
struct FInputActionValue;
class UAnimMontage;
class USphereComponent;
class UMyUserWidgetCPP;


UCLASS()// <-- se le llama Macro 
class PROJECTE25D_API AMyCharacterC : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyCharacterC();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	int combo = 0;
	int currentstep = 0;
	bool Isjumping = false;
	float horizontal = 0.f;
	bool IsPunching = false;
	bool Death = false;
	bool canDash = true;
	bool isDashing = false;
	bool isInvulnerable = false;
	float lastFlip = 1.f;
	bool specialAttack = false;
	 bool isGrounded = false;
	
	FTimerHandle timer;
	FTimerHandle timer1;
	FTimerHandle takeDamageTimer;
	FTimerHandle comboTimer;
	FTimerHandle dashTimer;
	FTimerHandle dashCooldownTimer;
	FTimerHandle specialAttackTimer;
	
	
	
	UPROPERTY(EditAnywhere,Category = Component)
		float damage;
	UPROPERTY(EditAnywhere,Category = Component)
		float damage2;
	
	UPROPERTY(EditAnywhere,Category = Variables)
		float dashspeed = 200.f;
	UPROPERTY(EditAnywhere,Category = Variables)
		float dashduration = .2f;
	UPROPERTY(EditAnywhere,Category = Variables)
		float dashcooldown = .5f;
	
	UPROPERTY(EditAnywhere,Category = Component)
		UCameraComponent* Camera;
	UPROPERTY(EditAnywhere,Category = Component)
		USphereComponent* punchLeftCollider;
	UPROPERTY(EditAnywhere,Category = Component)
		USphereComponent* punchRightCollider;
	UPROPERTY(EditAnywhere,Category = Component)
		USphereComponent*ScreamCollider;

	
	UPROPERTY(EditAnywhere,Category = Input)
	UInputMappingContext* mappingContext;
	UPROPERTY(EditAnywhere,Category = Input)
	UInputAction* moveAction;
	UPROPERTY(EditAnywhere,Category = Input)
    	UInputAction* jumpAction;
    UPROPERTY(EditAnywhere,Category = Input)
    	UInputAction* punchAction;
    UPROPERTY(EditAnywhere,Category = Input)
    	UInputAction* pauseAction;
	UPROPERTY(EditAnywhere,Category = Input)
	
		UInputAction* dashAction;
	UPROPERTY(EditAnywhere,Category = Input)
		UInputAction* screamAction;
	
		
    UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* punch1Montage;
	UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* punch2Montage;
	UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* punch3Montage;
	UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* punch4Montage;
	UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* screamMontage;
	UPROPERTY(EditAnywhere,Category = Anim)
		UAnimMontage* hitMontage;
	

	UPROPERTY(EditAnywhere,Category = UI)
		UMyUserWidgetCPP* gameplayWidget;
	UPROPERTY(EditAnywhere,Category = UI)
		TSubclassOf<UMyUserWidgetCPP> myUserWidgetClass;
	
	UPROPERTY(EditAnywhere,Category = Audio)
		USoundBase* jumpSFX;
	UPROPERTY(EditAnywhere,Category = Audio)
		USoundCue* hitSFX;
	UPROPERTY(EditAnywhere,Category = Audio)
		USoundBase* dashSFX;
	UPROPERTY(EditAnywhere,Category = Audio)
		USoundBase* screamSFX;
		
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move ( const FInputActionValue& _value);
	void Jumping ( const FInputActionValue& _value);
	void Punching ( const FInputActionValue& _value);
	void ContinueCombo();
	void Pausing ( const FInputActionValue& _value);
	void StopMovement ();
	void Dash (const FInputActionValue& _value );
	void ScreamAttack(const FInputActionValue& _value);
	
	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* OverlappedComponent,AActor* otherActor,UPrimitiveComponent* 
		otherOverlappedComponent,int otherBodyIndex, bool fromSweep,const FHitResult& sweepResult);
	
	UFUNCTION()
	void onScreamBeginOverlap(UPrimitiveComponent* OverlappedComponent,AActor* otherActor,UPrimitiveComponent* 
		otherOverlappedComponent,int otherBodyIndex, bool fromSweep,const FHitResult& sweepResult);

	void ActivateColliders();
	void DeactivateColliders();
	void TakeDamage(float _damage);
	void ReturnInput();
	void ReturnCombo();
	void PlayComboStep(int step);
	void EndDash();
	void ResetDash();
	void ActivateScream();
	void DeactivateScream();
	
	
};
