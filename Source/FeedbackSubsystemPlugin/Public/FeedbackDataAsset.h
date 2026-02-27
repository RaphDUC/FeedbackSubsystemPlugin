// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FeedbackDataAsset.generated.h"

class UNiagaraSystem;
class USoundBase;
class UCameraShakeBase;

/**
 * Data Asset that defines a complete feedback effect (Sound, VFX, Camera Shake).
 * It allows defining variations (random pitch/volume/scale) and manages limits (cooldown/max instances).
 */
UCLASS(BlueprintType)
class FEEDBACKSUBSYSTEMPLUGIN_API UFeedbackDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	/** The Sound to play (cue or wav). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* Sound;

	/** Random volume range [Min, Max]. A value is picked randomly between X and Y when played. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio", meta = (EditCondition = "Sound != nullptr"))
	FVector2D VolumeRange = FVector2D(1.f, 1.f);

	/** Random pitch range [Min, Max]. A value is picked randomly between X and Y when played. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio", meta = (EditCondition = "Sound != nullptr"))
	FVector2D PitchRange = FVector2D(0.9f, 1.1f);

	/** The Niagara Particle System to spawn. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	UNiagaraSystem* NiagaraSystem;

	/** Random scale range [Min, Max] for the particle system. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX", meta = (EditCondition = "NiagaraSystem != nullptr"))
	FVector2D VFXScaleRange = FVector2D(1.f, 1.f);

	/** The Camera Shake class to play. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	TSubclassOf<UCameraShakeBase> CameraShake;

	/** Minimum time (in seconds) that must pass before this specific feedback can be played again. Useful to prevent audio spam. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Limits")
	float Cooldown = 0.1f;

	/** Maximum number of instances of this feedback allowed to play in a single frame. Prevents performance drops and audio clipping. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Limits")
	int32 MaxInstancesPerFrame = 3;
};
