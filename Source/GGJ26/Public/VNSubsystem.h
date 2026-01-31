// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VNSubsystem.generated.h"

class UVNSceneData;
class UVNDialogueNode;
class UVNChoice;

/* =======================
 *  Delegates
 * ======================= */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVNNodeChanged, UVNDialogueNode*, Node);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVNLineStarted, const FVNDialogueLine&, Line);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVNSkipLine);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVNChoicesAvailable, const TArray<UVNChoice*>&, Choices);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVNSceneEnded);

/* =======================
 *  VN Subsystem
 * ======================= */

UCLASS()
class GGJ26_API UVNSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    /* ---- UWorldSubsystem ---- */
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

    /* ---- Scene Control ---- */
    UFUNCTION(BlueprintCallable)
    void StartScene(UVNSceneData* Scene);

    /* ---- Input ---- */
    UFUNCTION(BlueprintCallable)
    void AdvanceDialogue();

    UFUNCTION(BlueprintCallable)
    void SelectChoice(int32 ChoiceIndex);

    /* ---- UI → System ---- */
    UFUNCTION(BlueprintCallable)
    void OnLinePlaybackFinished();

    /* ---- Queries ---- */
    UFUNCTION(BlueprintPure)
    bool IsLinePlaying() const { return bIsLinePlaying; }

    UFUNCTION(BlueprintPure)
    int32 GetCurrentLineIndex() const { return CurrentLineIndex; }

    /* ---- Events ---- */
    UPROPERTY(BlueprintAssignable)
    FOnVNNodeChanged OnNodeChanged;

    UPROPERTY(BlueprintAssignable)
    FOnVNLineStarted OnLineStarted;

    UPROPERTY(BlueprintAssignable)
    FOnVNSkipLine OnSkipLine;

    UPROPERTY(BlueprintAssignable)
    FOnVNChoicesAvailable OnChoicesAvailable;

    UPROPERTY(BlueprintAssignable)
    FOnVNSceneEnded OnSceneEnded;

private:
    /* ---- Runtime State ---- */
    UPROPERTY()
    UVNSceneData* ActiveScene = nullptr;

    UPROPERTY()
    UVNDialogueNode* CurrentNode = nullptr;

    int32 CurrentLineIndex = INDEX_NONE;
    bool bIsLinePlaying = false;

    /* ---- Internal Flow ---- */
    void SetNode(UVNDialogueNode* NewNode);
    void PlayCurrentLine();
    void HandleNodeEnd();
};
