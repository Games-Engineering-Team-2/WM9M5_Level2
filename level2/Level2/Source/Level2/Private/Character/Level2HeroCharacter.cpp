// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2HeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/StartUpData/DataAssets_HeroStartUpData.h"
#include "DataAssets/Input/Level2DataAsset_inputConfig.h"
#include "Components/Input/Level2InputComponent.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "Level2GameplayTags.h"
#include "Weapon/Level2HeroWeapon.h"


template<class UserObject, typename CallbackFunc>
void BindNativeInputAction(
	UEnhancedInputComponent* EnhancedInputComponent,
	const ULevel2DataAsset_inputConfig* InInputConfig,
	const FGameplayTag& InInputTag,
	ETriggerEvent TriggerEvent,
	UserObject* ContextObject,
	CallbackFunc Func)
{
	check(EnhancedInputComponent);
	check(InInputConfig);

	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		EnhancedInputComponent->BindAction(FoundAction, TriggerEvent, ContextObject, Func);
	}
}

template<class UserObject, typename CallbackFunc>
void BindAbilityInputAction(
	UEnhancedInputComponent* EnhancedInputComponent,
	const ULevel2DataAsset_inputConfig* InInputConfig,
	UserObject* ContextObject,
	CallbackFunc InputPressedFunc,
	CallbackFunc InputReleasedFunc)
{
	check(EnhancedInputComponent);
	check(InInputConfig);

	for (const FLevel2InputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;

		EnhancedInputComponent->BindAction(
			AbilityInputActionConfig.InputAction,
			ETriggerEvent::Started,
			ContextObject,
			InputPressedFunc,
			AbilityInputActionConfig.InputTag);

		EnhancedInputComponent->BindAction(
			AbilityInputActionConfig.InputAction,
			ETriggerEvent::Completed,
			ContextObject,
			InputReleasedFunc,
			AbilityInputActionConfig.InputTag);
	}
}

ALevel2HeroCharacter::ALevel2HeroCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(GetMesh(), TEXT("Camera_FP"));
	FollowCamera->SetRelativeLocation(FVector::ZeroVector);
	FollowCamera->SetRelativeRotation(FRotator::ZeroRotator);
	FollowCamera->bUsePawnControlRotation = true;


	/*CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SocketOffset = FVector(0.f, 60.f, 70.f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = false;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->SetRelativeLocation(FVector::ZeroVector);
	FollowCamera->SetRelativeRotation(FRotator::ZeroRotator);
	FollowCamera->bUsePawnControlRotation = false;
	*/
	
	bUseControllerRotationYaw = true;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
}

void ALevel2HeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// 主角在被玩家控制时，把开局 DataAsset 里的能力/效果发到 ASC 上。
	if (!CharacterStartUpData.IsNull())
	{
		if (ULevel2DataAssets_StartUpData* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(Level2AbilitySystemComponent);
		}
	}
}

void ALevel2HeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	//Super::SetupPlayerInputComponent(PlayerInputComponent);


	if (!InputConfigDataAsset)
	{
		UE_LOG(LogTemp, Error, TEXT("InputConfigDataAsset is null on %s"), *GetName());
		return;
	}


	// Enhanced Input 的映射上下文需要加到 LocalPlayer 子系统里。
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefultMappingContext, 0);

	// 自定义输入组件内部会根据 DataAsset 里配置的 Tag 查找 InputAction。
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent >(PlayerInputComponent);

	// 原生输入: 直接绑定到 C++ 函数。
	BindNativeInputAction(EnhancedInputComponent, InputConfigDataAsset, Level2GameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	BindNativeInputAction(EnhancedInputComponent, InputConfigDataAsset, Level2GameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
	BindAbilityInputAction(EnhancedInputComponent, InputConfigDataAsset, this, &ThisClass::Input_AbilityInputPressed, &ThisClass::Input_AbilityInputReleased);
}

void ALevel2HeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	// Enhanced Input 的 Move 输入一般是二维向量:
	// X 表示左右，Y 表示前后。
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

	// 只取控制器的 Yaw，让角色在地面平面内移动。
	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f) {
		// 把“前方单位向量”旋转到当前相机朝向下，再作为真实前进方向。
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MovementVector.Y);
	}
	if (MovementVector.X != 0.f) {
		// 同理，得到相机视角下的右方向。
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ALevel2HeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	// Look 输入也是二维向量:
	// X 控制左右看，Y 控制上下看。
	const FVector2D LoolAxisVector = InputActionValue.Get<FVector2D>();

	if (LoolAxisVector.X != 0.f) {
		AddControllerYawInput(LoolAxisVector.X);
	}
	if (LoolAxisVector.Y != 0.f) {
		AddControllerPitchInput(LoolAxisVector.Y);
	}
}

void ALevel2HeroCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	UE_LOG(LogTemp, Warning, TEXT("Input_AbilityInputPressed: %s"), *InInputTag.ToString());
	Level2AbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void ALevel2HeroCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	Level2AbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}

void ALevel2HeroCharacter::BeginPlay()
{
	Super::BeginPlay();
	FollowCamera->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Camera_FP"));

	FollowCamera->SetRelativeLocation(FVector::ZeroVector);
	FollowCamera->SetRelativeRotation(FRotator::ZeroRotator);

}

void ALevel2HeroCharacter::EquipWeapon(ALevel2HeroWeapon* WeaponToEquip)
{
	CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Camera_FP"));

}

