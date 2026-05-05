// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Level2Weapon.h"
#include "Components/BoxComponent.h"
// Sets default values
ALevel2Weapon::ALevel2Weapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	// 武器 Mesh 作为根组件。
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));

	SetRootComponent(WeaponMesh);

}

// Called when the game starts or when spawned
void ALevel2Weapon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame


