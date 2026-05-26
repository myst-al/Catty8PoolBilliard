// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

class UCatty8GameInstance;

DECLARE_DELEGATE(FOnCollectionBack)

class CATTY8POOLBILLIARD_API SCatty8CatCollection : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8CatCollection) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UCatty8GameInstance>, GameInstance)
		SLATE_EVENT(FOnCollectionBack, OnBackClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TWeakObjectPtr<UCatty8GameInstance> GameInstancePtr;
	FOnCollectionBack OnBack;

	FReply HandleBack() { OnBack.ExecuteIfBound(); return FReply::Handled(); }
};
