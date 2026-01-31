// Fill out your copyright notice in the Description page of Project Settings.


#include "VNSubsystem.h"
#include "VNSceneData.h"
#include "VNDialogueNode.h"
#include "VNChoice.h"

bool UVNSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
    return true;
}

/* =======================
 *  Scene Control
 * ======================= */

void UVNSubsystem::StartScene(UVNSceneData* Scene)
{
    if (!Scene || !Scene->EntryNode)
    {
        return;
    }

    ActiveScene = Scene;
    SetNode(Scene->EntryNode);
}

void UVNSubsystem::SetNode(UVNDialogueNode* NewNode)
{
    if (!NewNode)
    {
        OnSceneEnded.Broadcast();
        return;
    }

    CurrentNode = NewNode;
    CurrentLineIndex = 0;
    bIsLinePlaying = false;

    OnNodeChanged.Broadcast(CurrentNode);
    PlayCurrentLine();
}

/* =======================
 *  Line Playback
 * ======================= */

void UVNSubsystem::PlayCurrentLine()
{
    if (!CurrentNode ||
        !CurrentNode->Lines.IsValidIndex(CurrentLineIndex))
    {
        return;
    }

    bIsLinePlaying = true;

    const FVNDialogueLine& Line =
        CurrentNode->Lines[CurrentLineIndex];

    OnLineStarted.Broadcast(Line);
}

void UVNSubsystem::OnLinePlaybackFinished()
{
    bIsLinePlaying = false;
}

/* =======================
 *  Input Handling
 * ======================= */

void UVNSubsystem::AdvanceDialogue()
{
    if (!CurrentNode)
    {
        OnSceneEnded.Broadcast();
        return;
    }

    // 1️⃣ Line still playing → skip it
    if (bIsLinePlaying)
    {
        OnSkipLine.Broadcast();
        return;
    }

    // 2️⃣ Advance to next line
    CurrentLineIndex++;

    if (CurrentNode->Lines.IsValidIndex(CurrentLineIndex))
    {
        PlayCurrentLine();
        return;
    }

    // 3️⃣ Node finished
    HandleNodeEnd();
}

/* =======================
 *  Node End Logic
 * ======================= */

void UVNSubsystem::HandleNodeEnd()
{
    // Pause for choices
    if (CurrentNode->Choices.Num() > 0)
    {
        OnChoicesAvailable.Broadcast(CurrentNode->Choices);
        return;
    }

    // Auto-transition
    if (CurrentNode->NextNode)
    {
        SetNode(CurrentNode->NextNode);
        return;
    }

    // Scene end
    OnSceneEnded.Broadcast();
}

/* =======================
 *  Choice Selection
 * ======================= */

void UVNSubsystem::SelectChoice(int32 ChoiceIndex)
{
    if (!CurrentNode ||
        !CurrentNode->Choices.IsValidIndex(ChoiceIndex))
    {
        return;
    }

    UVNChoice* Choice = CurrentNode->Choices[ChoiceIndex];
    if (!Choice)
    {
        return;
    }

    // (Affinity / flags would go here)

    SetNode(Choice->NextNode);
}
