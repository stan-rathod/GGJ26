// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VNSceneData.generated.h"

class UVNDialogueNode;

UCLASS(BlueprintType)
class GGJ26_API UVNSceneData : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName SceneID;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UVNDialogueNode* EntryNode;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TSoftObjectPtr<UTexture2D> Background;
};
