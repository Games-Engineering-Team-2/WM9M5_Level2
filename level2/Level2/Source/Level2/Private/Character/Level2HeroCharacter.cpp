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
#include "GameplayEffectTypes.h"
#include "Level2GameplayTags.h"
#include "Weapon/Level2HeroWeapon.h"
#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystem/Level2WeaponAttributeSwet.h"
#include "UI/Level2CrosshairWidget.h"
#include "Blueprint/UserWidget.h"
namespace
{
	UEnhancedInputLocalPlayerSubsystem* GetHeroInputSubsystem(const APawn* Pawn)
	{
		if (!Pawn)
		{
			return nullptr;
		}

		const APlayerController* PlayerController = Cast<APlayerController>(Pawn->GetController());
		if (!PlayerController)
		{
			return nullptr;
		}

		ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
		return LocalPlayer ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer) : nullptr;
	}
}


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
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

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

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
}

ALevel2HeroWeapon* ALevel2HeroCharacter::GetCurrentWeapon()
{
	return CurrentWeapon;
}

void ALevel2HeroCharacter::InitializerAttributes()
{
	if (!Level2AbilitySystemComponent || !DefaultAttributeEffect)
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = Level2AbilitySystemComponent->MakeEffectContext();

	EffectContext.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = Level2AbilitySystemComponent->MakeOutgoingSpec(DefaultAttributeEffect, 1.0f, EffectContext);

	if (SpecHandle.IsValid())
	{
		Level2AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void ALevel2HeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);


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
		//UE_LOG(LogTemp, Error, TEXT("InputConfigDataAsset is null on %s"), *GetName());
		return;
	}



	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefultMappingContext, 0);


	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent >(PlayerInputComponent);


	BindNativeInputAction(EnhancedInputComponent, InputConfigDataAsset, Level2GameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	BindNativeInputAction(EnhancedInputComponent, InputConfigDataAsset, Level2GameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
	BindAbilityInputAction(EnhancedInputComponent, InputConfigDataAsset, this, &ThisClass::Input_AbilityInputPressed, &ThisClass::Input_AbilityInputReleased);
}

void ALevel2HeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{

	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();


	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	if (DoesActorHaveTag(Level2GameplayTags::Shared_Status_Dead)) {
		return;
	}

	if (MovementVector.Y != 0.f) {

		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MovementVector.Y);
	}
	if (MovementVector.X != 0.f) {

		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ALevel2HeroCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!CrosshairWidgetInstance)
	{
		CreateCrosshairWidget();
	}

	if (!Controller)
	{
		return;
	}

	CurrentViewYawOffset = FMath::FInterpTo(CurrentViewYawOffset, TargetViewYawOffset, DeltaSeconds, ViewOffsetInterpSpeed);
	CurrentViewPitchOffset = FMath::FInterpTo(CurrentViewPitchOffset, TargetViewPitchOffset, DeltaSeconds, ViewOffsetInterpSpeed);

	const float DeltaYaw = CurrentViewYawOffset - AppliedViewYawOffset;
	const float DeltaPitch = CurrentViewPitchOffset - AppliedViewPitchOffset;

	if (!FMath::IsNearlyZero(DeltaYaw))
	{
		AddControllerYawInput(DeltaYaw);
		AppliedViewYawOffset = CurrentViewYawOffset;
	}

	if (!FMath::IsNearlyZero(DeltaPitch))
	{
		AddControllerPitchInput(DeltaPitch);
		AppliedViewPitchOffset = CurrentViewPitchOffset;
	}

	if (bRecoverViewInput)
	{
		TargetViewYawOffset = FMath::FInterpTo(TargetViewYawOffset, 0.0f, DeltaSeconds, ViewOffsetRecoverySpeed);
		TargetViewPitchOffset = FMath::FInterpTo(TargetViewPitchOffset, 0.0f, DeltaSeconds, ViewOffsetRecoverySpeed);

		if (FMath::IsNearlyZero(TargetViewYawOffset, KINDA_SMALL_NUMBER)
			&& FMath::IsNearlyZero(TargetViewPitchOffset, KINDA_SMALL_NUMBER)
			&& FMath::IsNearlyZero(CurrentViewYawOffset, KINDA_SMALL_NUMBER)
			&& FMath::IsNearlyZero(CurrentViewPitchOffset, KINDA_SMALL_NUMBER))
		{
			TargetViewYawOffset = 0.0f;
			TargetViewPitchOffset = 0.0f;
			CurrentViewYawOffset = 0.0f;
			CurrentViewPitchOffset = 0.0f;
			AppliedViewYawOffset = 0.0f;
			AppliedViewPitchOffset = 0.0f;
			bRecoverViewInput = false;
		}
	}
}

void ALevel2HeroCharacter::AddYawViewInput(float ScaleValue)
{
	if (FMath::IsNearlyZero(ScaleValue))
	{
		return;
	}

	bRecoverViewInput = false;
	TargetViewYawOffset += ScaleValue;
}

void ALevel2HeroCharacter::AddPitchViewInput(float ScaleValue)
{
	if (FMath::IsNearlyZero(ScaleValue))
	{
		return;
	}

	bRecoverViewInput = false;
	TargetViewPitchOffset += ScaleValue;
}

void ALevel2HeroCharacter::RecoverViewInput()
{
	ResetShotsFired();
	bRecoverViewInput = true;
}

void ALevel2HeroCharacter::TriggerCrosshairAlphaFade()
{
	if (!CrosshairWidgetInstance)
	{
		CreateCrosshairWidget();
	}

	if (CrosshairWidgetInstance)
	{
		CrosshairWidgetInstance->TriggerCrosshairAlphaFade();
	}
}

void ALevel2HeroCharacter::DelayRemoveRunningStatus(float DelaySeconds)
{
	if (!GetWorld())
	{
		return;
	}

	GetWorld()->GetTimerManager().ClearTimer(RemoveRunningStatusTimerHandle);
	GetWorld()->GetTimerManager().SetTimer(
		RemoveRunningStatusTimerHandle,
		this,
		&ALevel2HeroCharacter::RemoveRunningStatus,
		FMath::Max(DelaySeconds, 0.0f),
		false
	);
}

void ALevel2HeroCharacter::SetMaxMovementSpeed(float NewMaxWalkSpeed)
{
	if (UCharacterMovementComponent* CharacterMovementComponent = GetCharacterMovement())
	{
		CharacterMovementComponent->MaxWalkSpeed = FMath::Max(NewMaxWalkSpeed, 0.0f);
	}
}

void ALevel2HeroCharacter::RegisterShotFired(int32 ShotCount)
{
	ShotsFired += FMath::Max(ShotCount, 0);
	UpdateCrosshairWidgetSpread();
}

void ALevel2HeroCharacter::ResetShotsFired()
{
	ShotsFired = 0;
	UpdateCrosshairWidgetSpread();
}

float ALevel2HeroCharacter::GetCurrentBulletSpreadOffset() const
{
	const float SpreadOffset = BaseBulletSpreadOffset + (ShotsFired * BulletSpreadIncreasePerShot);
	return FMath::Min(SpreadOffset, MaxBulletSpreadOffset);
}

void ALevel2HeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{

	const FVector2D LoolAxisVector = InputActionValue.Get<FVector2D>();
	if (DoesActorHaveTag(Level2GameplayTags::Shared_Status_Dead)) {
		return;
	}
	if (LoolAxisVector.X != 0.f) {
		AddControllerYawInput(LoolAxisVector.X);
	}
	if (LoolAxisVector.Y != 0.f) {
		AddControllerPitchInput(LoolAxisVector.Y);
	}
}

void ALevel2HeroCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	//UE_LOG(LogTemp, Warning, TEXT("Input_AbilityInputPressed: %s"), *InInputTag.ToString());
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

	if (PrimaryWeapon)
	{
		CurrentPrimaryWeapon = GetWorld()->SpawnActor<ALevel2HeroWeapon>(PrimaryWeapon);
		CurrentPrimaryWeapon->SetWeaponOwnerCharacter(this);
	}

	if (SecondaryWeapon)
	{
		CurrentSecondaryWeapon = GetWorld()->SpawnActor<ALevel2HeroWeapon>(SecondaryWeapon);
		CurrentSecondaryWeapon->SetWeaponOwnerCharacter(this);
	}

	if (CurrentPrimaryWeapon)
	{
		CurrentPrimaryWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Weapon"));
		CurrentSecondaryWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Weapon"));
	}

	if (CurrentSecondaryWeapon)
	{
		CurrentSecondaryWeapon->SetWeaponActive(false);
	}

	EquipWeapon(CurrentPrimaryWeapon);
	//InitializerAttributes();
	RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmo);
	CreateCrosshairWidget();
	UpdateCrosshairWidgetSpread();
}

void ALevel2HeroCharacter::EquipWeapon(ALevel2HeroWeapon* WeaponToEquip)
{
	if (!WeaponToEquip)
	{
		return;
	}

	if (CurrentWeapon == WeaponToEquip)
	{
		return;
	}

	if (CurrentWeapon && CurrentWeapon != WeaponToEquip)
	{
		RemoveWeaponInputMappingContext(CurrentWeapon);
		RemoveWeaponAbilities(CurrentWeapon);
		CurrentWeapon->SetWeaponActive(false);
		//CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Weapon"));
	}

	CurrentWeapon = WeaponToEquip;
	CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("Weapon"));
	CurrentWeapon->SetWeaponActive(true);

	AddWeaponInputMappingContext(CurrentWeapon);
	GrantWeaponAbilities(CurrentWeapon);
	

		
		float Value = CurrentWeapon->GetAbilitySystemComponent()->GetNumericAttribute(ULevel2WeaponAttributeSwet::GetCurrentAmmonAttribute());
		if (Value <= 0) {
			AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmo);
		}
		else {
			RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmo);
		}

		float AmmunitionValue = CurrentWeapon->GetAbilitySystemComponent()->GetNumericAttribute(ULevel2WeaponAttributeSwet::GetReadyAmmunitionAttribute());
		if (AmmunitionValue <= 0) {
			AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmunition);
		}
		else {
			RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmunition);
		}
	
	
}

FTransform ALevel2HeroCharacter::GetShotPosition()
{
	 FVector CameraLocation =FollowCamera->GetComponentLocation();

	 FVector Forward =FollowCamera->GetForwardVector();

	// 前方100单位
	 FVector SpawnLocation =CameraLocation + Forward * 100.f;

	 FRotator SpawnRotation =FollowCamera->GetComponentRotation();

	return FTransform(SpawnRotation, SpawnLocation);
}



void ALevel2HeroCharacter::AddWeaponInputMappingContext(ALevel2HeroWeapon* WeaponToAdd, int32 MappingPriority)
{
	if (!WeaponToAdd)
	{
		return;
	}

	UInputMappingContext* WeaponMappingContext = WeaponToAdd->HeroWeaponData.WeaponInputMappingContext;
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = GetHeroInputSubsystem(this);
	if (InputSubsystem && WeaponMappingContext)
	{
		InputSubsystem->AddMappingContext(WeaponMappingContext, MappingPriority);
	}
}

void ALevel2HeroCharacter::RemoveWeaponInputMappingContext(ALevel2HeroWeapon* WeaponToRemove)
{
	if (!WeaponToRemove)
	{
		return;
	}

	UInputMappingContext* WeaponMappingContext = WeaponToRemove->HeroWeaponData.WeaponInputMappingContext;
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = GetHeroInputSubsystem(this);
	if (InputSubsystem && WeaponMappingContext)
	{
		InputSubsystem->RemoveMappingContext(WeaponMappingContext);
	}
}
FVector ALevel2HeroCharacter::GetTargetLocation(float TraceDistance) const
{
	if (!FollowCamera)
	{
		return GetActorLocation();
	}

	const FVector TraceStart = FollowCamera->GetComponentLocation();
	const FVector TraceEnd = TraceStart + (FollowCamera->GetForwardVector() * TraceDistance);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(HeroTargetTrace), false, this);
	QueryParams.AddIgnoredActor(this);

	if (CurrentWeapon)
	{
		QueryParams.AddIgnoredActor(CurrentWeapon);
	}

	if (GetWorld() && GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
	{
		return HitResult.ImpactPoint;
	}

	return TraceEnd;
}

void ALevel2HeroCharacter::GrantWeaponAbilities(ALevel2HeroWeapon* WeaponToGrant)
{
	if (!WeaponToGrant || !Level2AbilitySystemComponent)
	{
		return;
	}

	TArray<FGameplayAbilitySpecHandle> GrantedSpecHandles;
	Level2AbilitySystemComponent->GrantHeroWeaponAbilities(WeaponToGrant->HeroWeaponData.DefaultWeaponAbilities, 1, GrantedSpecHandles);
	WeaponToGrant->AssignGrantedAbilitySpecHandles(GrantedSpecHandles);
}

void ALevel2HeroCharacter::RemoveWeaponAbilities(ALevel2HeroWeapon* WeaponToRemove)
{
	if (!WeaponToRemove || !Level2AbilitySystemComponent)
	{
		return;
	}

	TArray<FGameplayAbilitySpecHandle> SpecHandlesToRemove = WeaponToRemove->GetGrantedAbilitySpecHandles();
	Level2AbilitySystemComponent->RemovedGrantedHeroWeaponAbilities(SpecHandlesToRemove);
	WeaponToRemove->ClearGrantedAbilitySpecHandles();
}

void ALevel2HeroCharacter::CreateCrosshairWidget()
{
	if (CrosshairWidgetInstance || !CrosshairWidgetClass)
	{
		return;
	}

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController || !PlayerController->IsLocalController())
	{
		return;
	}

	CrosshairWidgetInstance = CreateWidget<ULevel2CrosshairWidget>(PlayerController, CrosshairWidgetClass);
	if (CrosshairWidgetInstance)
	{
		CrosshairWidgetInstance->AddToViewport();
	}
}

void ALevel2HeroCharacter::UpdateCrosshairWidgetSpread()
{
	if (CrosshairWidgetInstance)
	{
		CrosshairWidgetInstance->UpdateCrosshairSpread(GetCurrentBulletSpreadOffset());
	}
}

void ALevel2HeroCharacter::RemoveRunningStatus()
{
	RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_Running);
}
