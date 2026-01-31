// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VNTypes.h"
#include "VNDialogueNode.generated.h"

class UVNChoice;

UCLASS(BlueprintType)
class GGJ26_API UVNDialogueNode : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FVNDialogueLine> Lines;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<UVNChoice*> Choices;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UVNDialogueNode* NextNode;
};
