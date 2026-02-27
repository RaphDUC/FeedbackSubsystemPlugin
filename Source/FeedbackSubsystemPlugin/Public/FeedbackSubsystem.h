// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "FeedbackSubsystem.generated.h"

class UFeedbackDataAsset;
class USoundBase;
class UNiagaraSystem;
class UCameraShakeBase;

/**
 * World Subsystem managing audio, visual, and haptic feedback (Camera Shake).
 * It centralizes feedback playback to add logic for "throttling" (limiting the number of sounds/particles)
 * and avoiding spamming effects.
 */
UCLASS()
class FEEDBACKSUBSYSTEMPLUGIN_API UFeedbackSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/**
	 * Plays a complete feedback (Sound, VFX, Shake) at a specific location.
	 * 
	 * @param Data - The DataAsset containing the feedback definitions.
	 * @param Location - World location where the effect should be played.
	 * @param Rotation - Rotation for the VFX (optional).
	 */
	UFUNCTION(BlueprintCallable, Category = "Feedback")
	void PlayFeedbackAtLocation(UFeedbackDataAsset* Data, FVector Location, FRotator Rotation = FRotator::ZeroRotator);

	/**
	 * Plays a complete feedback attached to a component.
	 * Useful for effects following a moving object (e.g., a projectile).
	 * 
	 * @param Data - The DataAsset containing the feedback definitions.
	 * @param AttachToComponent - The component to attach the effects to.
	 * @param SocketName - Optional socket name to attach to.
	 * @param LocationOffset - Relative location offset.
	 * @param RotationOffset - Relative rotation offset.
	 */
	UFUNCTION(BlueprintCallable, Category = "Feedback")
	void PlayFeedbackAttached(UFeedbackDataAsset* Data, USceneComponent* AttachToComponent, FName SocketName = NAME_None, FVector LocationOffset = FVector::ZeroVector, FRotator RotationOffset = FRotator::ZeroRotator);

	/**
	 * Helper helper to play a camera shake with standard attenuation.
	 * Wrapper around UGameplayStatics::PlayWorldCameraShake.
	 * 
	 * @param Shake - The CameraShake class to play.
	 * @param Location - The epicenter of the shake.
	 * @param InnerRadius - Radius where the shake is at full intensity.
	 * @param OuterRadius - Radius where the shake stops being felt.
	 * @param Falloff - How quickly the intensity drops between Inner and Outer radius.
	 * @param bOrientShakeTowardsEpicenter - If true, shakes the camera based on the direction of the epicenter.
	 */
	UFUNCTION(BlueprintCallable, Category = "Feedback")
	void PlayCameraShake(TSubclassOf<UCameraShakeBase> Shake, FVector Location, float InnerRadius = 0.f, float OuterRadius = 2000.f, float Falloff = 1.f, bool bOrientShakeTowardsEpicenter = false);

	/** If true, draws debug spheres at feedback locations. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Feedback|Debug")
	bool bDebugLook = false;

private:
	/** Map storing the last playback time of each DataAsset to manage Cooldowns. */
	UPROPERTY()
	TMap<UFeedbackDataAsset*, float> LastPlayedMap;

	/** Map counting the number of instances played this frame to manage MaxInstancesPerFrame. */
	UPROPERTY()
	TMap<UFeedbackDataAsset*, int32> FrameCountMap;
	
	/** Tracks the current frame number to reset FrameCountMap. */
	uint32 LastFrameNumber = 0;

	/**
	 * Checks if a feedback can be played based on its Cooldown and MaxInstancesPerFrame limits.
	 * Updates the internal counters if it returns true.
	 * 
	 * @param Data - The feedback data to check.
	 * @return True if the feedback can be played, False otherwise.
	 */
	bool CanPlay(UFeedbackDataAsset* Data);
};
