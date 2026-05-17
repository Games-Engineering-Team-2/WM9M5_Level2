#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyState_HitWindow.generated.h"

// 攻击命中窗口的 NotifyState
// 在 Montage 时间轴上拉一段，Begin 时开 hitbox，End 时关 hitbox
//
// Hit window notify state. Drag a region on the montage track:
// Begin enables the enemy's attack hitbox, End disables it.
UCLASS(meta = (DisplayName = "Hit Window"))
class LEVEL2_API UAnimNotifyState_HitWindow : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float TotalDuration, const FAnimNotifyEventReference& EventReference) override;

	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
};
