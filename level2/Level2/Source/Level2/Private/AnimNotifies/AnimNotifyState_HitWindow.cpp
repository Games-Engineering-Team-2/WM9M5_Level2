#include "AnimNotifies/AnimNotifyState_HitWindow.h"

#include "Character/Level2EnemyCharacter.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotifyState_HitWindow::NotifyBegin(USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation, float TotalDuration,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!MeshComp)
	{
		return;
	}
	if (ALevel2EnemyCharacter* Enemy = Cast<ALevel2EnemyCharacter>(MeshComp->GetOwner()))
	{
		Enemy->EnableAttackHitbox();
	}
}

void UAnimNotifyState_HitWindow::NotifyEnd(USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (!MeshComp)
	{
		return;
	}
	if (ALevel2EnemyCharacter* Enemy = Cast<ALevel2EnemyCharacter>(MeshComp->GetOwner()))
	{
		Enemy->DisableAttackHitbox();
	}
}
