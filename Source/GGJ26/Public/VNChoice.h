// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "VNChoice.generated.h"

class UVNDialogueNode;

UCLASS(BlueprintType)
class GGJ26_API UVNChoice : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText ChoiceText;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UVNDialogueNode* NextNode;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TMap<FName, int32> RelationshipChanges;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FGameplayTagContainer RequiredFlags;
};
