// Fill out your copyright notice in the Description page of Project Settings.


#include "FeedbackSubsystem.h"
#include "FeedbackDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "DrawDebugHelpers.h"

// Checks if a feedback can be played based on temporal and per-frame limits.
bool UFeedbackSubsystem::CanPlay(UFeedbackDataAsset* Data)
{
	if (!Data) return false;

	// Manage throttling per Frame
	// We reset the counter if the frame number has changed since the last call.
	uint32 CurrentFrame = GFrameNumber;
	if (CurrentFrame != LastFrameNumber)
	{
		FrameCountMap.Empty();
		LastFrameNumber = CurrentFrame;
	}

	// Check if we have exceeded the max instances allowed for this frame.
	int32& Count = FrameCountMap.FindOrAdd(Data);
	if (Count >= Data->MaxInstancesPerFrame)
	{
		return false; // Saturation for this frame
	}
	Count++;

	// Manage Temporal Cooldown
	// If Cooldown is 0 or less, we ignore this check.
	if (Data->Cooldown <= 0.f) return true;

	float CurrentTime = GetWorld()->GetTimeSeconds();
	if (LastPlayedMap.Contains(Data))
	{
		// If the time since the last playback is less than the cooldown, we block.
		if (CurrentTime - LastPlayedMap[Data] < Data->Cooldown)
			return false; // Too soon!
	}
    
	// Update the last playback time
	LastPlayedMap.Add(Data, CurrentTime);
	
	return true;
}

// Plays feedback effects (Sound, VFX, Shake) at a static world location.
void UFeedbackSubsystem::PlayFeedbackAtLocation(UFeedbackDataAsset* Data, FVector Location, FRotator Rotation)
{
	if (!CanPlay(Data)) return;

	// 1. Sound with pitch/volume variations
	if (Data->Sound)
	{
		float Volume = FMath::RandRange(Data->VolumeRange.X, Data->VolumeRange.Y);
		float Pitch = FMath::RandRange(Data->PitchRange.X, Data->PitchRange.Y);
		UGameplayStatics::PlaySoundAtLocation(this, Data->Sound, Location, Volume, Pitch);
	}

	// 2. VFX with random scale variation
	if (Data->NiagaraSystem)
	{
		UNiagaraComponent* FX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Data->NiagaraSystem, Location, Rotation);
		if (FX)
		{
			float Scale = FMath::RandRange(Data->VFXScaleRange.X, Data->VFXScaleRange.Y);
			FX->SetWorldScale3D(FVector(Scale));
		}
	}

	// 3. Camera Shake
	if (Data->CameraShake)
		PlayCameraShake(Data->CameraShake, Location);

	// Debug visualization
	if (bDebugLook)
	{
		DrawDebugSphere(GetWorld(), Location, 50.f, 12, FColor::Cyan, false, 3.f);
	}
}

// Plays feedback effects attached to a Scene Component (follows the object).
void UFeedbackSubsystem::PlayFeedbackAttached(UFeedbackDataAsset* Data, USceneComponent* AttachToComponent, FName SocketName, FVector LocationOffset, FRotator RotationOffset)
{
	if (!CanPlay(Data) || !AttachToComponent) return;

	// 1. Attached Sound
	if (Data->Sound)
	{
		float Volume = FMath::RandRange(Data->VolumeRange.X, Data->VolumeRange.Y);
		float Pitch = FMath::RandRange(Data->PitchRange.X, Data->PitchRange.Y);
		
		UGameplayStatics::SpawnSoundAttached(
			Data->Sound, 
			AttachToComponent, 
			SocketName, 
			LocationOffset, 
			FRotator::ZeroRotator, 
			EAttachLocation::KeepRelativeOffset, 
			false, 
			Volume, 
			Pitch, 
			0.f, 
			nullptr, 
			nullptr, 
			true
		);
	}

	// 2. Attached VFX
	if (Data->NiagaraSystem)
	{
		UNiagaraComponent* FX = UNiagaraFunctionLibrary::SpawnSystemAttached(Data->NiagaraSystem, AttachToComponent, SocketName, LocationOffset, RotationOffset, EAttachLocation::KeepRelativeOffset, true);
		if (FX)
		{
			float Scale = FMath::RandRange(Data->VFXScaleRange.X, Data->VFXScaleRange.Y);
			FX->SetWorldScale3D(FVector(Scale));
		}
	}

	// 3. Shake (Note: Shake is typically spatial in UE, so we play it at the component's current location)
	if (Data->CameraShake)
	{
		PlayCameraShake(Data->CameraShake, AttachToComponent->GetComponentLocation());
	}
	
	// Debug visualization
	if (bDebugLook)
	{
		DrawDebugSphere(GetWorld(), AttachToComponent->GetComponentLocation(), 50.f, 12, FColor::Magenta, false, 3.f);
	}
}

// Wrapper to play a Camera Shake in the world.
void UFeedbackSubsystem::PlayCameraShake(TSubclassOf<UCameraShakeBase> Shake, FVector Location, float InnerRadius, float OuterRadius, float Falloff, bool bOrientShakeTowardsEpicenter)
{
	if(!Shake) return;

	// PlayWorldCameraShake plays the shake on all local PlayerControllers.
	// In a Listen Server scenario, this plays on the server player.
	// For remote clients, this call needs to happen on their machine (via RPCs or replication elsewhere).
	// PlayWorldCameraShake handles distance attenuation automatically.
	UGameplayStatics::PlayWorldCameraShake(this, Shake, Location, InnerRadius, OuterRadius, Falloff, bOrientShakeTowardsEpicenter);
}