// Copyright Catty8 Pool Billiard.

#include "Challenges/DailyChallengeSystem.h"
#include "Catty8PoolBilliard.h"

FDateTime UDailyChallengeSystem::GetTodaysDate() const
{
	const FDateTime Now = FDateTime::Now();
	return FDateTime(Now.GetYear(), Now.GetMonth(), Now.GetDay());
}

int32 UDailyChallengeSystem::SeedFromDate(const FDateTime& Date) const
{
	// Stable seed so every player on the same day gets the same challenge set.
	return Date.GetYear() * 10000 + Date.GetMonth() * 100 + Date.GetDay();
}

void UDailyChallengeSystem::EnsureTodaysChallenges()
{
	const FDateTime Today = GetTodaysDate();
	if (Today == ChallengesGeneratedFor && TodaysChallenges.Num() == 3) { return; }

	ChallengesGeneratedFor = Today;
	GenerateChallenges();
	OnChallengesRefreshed.Broadcast();
}

void UDailyChallengeSystem::GenerateChallenges()
{
	TodaysChallenges.Empty();

	const int32 Seed = SeedFromDate(ChallengesGeneratedFor);
	FRandomStream RNG(Seed);

	// Pool of challenge templates.
	struct FTemplate
	{
		EDailyChallengeType Type;
		int32 MinTarget;
		int32 MaxTarget;
	};
	const FTemplate Pool[] = {
		{ EDailyChallengeType::WinMatch,       1, 2 },
		{ EDailyChallengeType::PocketNBalls,   8, 20 },
		{ EDailyChallengeType::PetNCats,       3, 8 },
		{ EDailyChallengeType::WinDrunk,       1, 1 },
		{ EDailyChallengeType::WinSober,       1, 1 },
		{ EDailyChallengeType::WinHardOrAbove, 1, 1 },
		{ EDailyChallengeType::ScoreOverN,     1500, 3500 },
		{ EDailyChallengeType::ComboShot,      1, 2 },
	};
	const int32 PoolCount = UE_ARRAY_COUNT(Pool);

	// Pick 3 distinct templates.
	TArray<int32> PickedIndices;
	while (PickedIndices.Num() < 3 && PickedIndices.Num() < PoolCount)
	{
		const int32 Idx = RNG.RandRange(0, PoolCount - 1);
		if (!PickedIndices.Contains(Idx)) { PickedIndices.Add(Idx); }
	}

	for (int32 Idx : PickedIndices)
	{
		const FTemplate& T = Pool[Idx];
		const int32 Target = RNG.RandRange(T.MinTarget, T.MaxTarget);
		TodaysChallenges.Add(MakeChallenge(T.Type, Target));
	}
}

FDailyChallenge UDailyChallengeSystem::MakeChallenge(EDailyChallengeType Type, int32 Target) const
{
	FDailyChallenge Ch;
	Ch.Type = Type;
	Ch.Target = FMath::Max(1, Target);
	Ch.Progress = 0;
	Ch.bCompleted = false;
	switch (Type)
	{
		case EDailyChallengeType::WinMatch:
			Ch.DisplayText = FString::Printf(TEXT("Win %d match%s today"), Target, Target == 1 ? TEXT("") : TEXT("es"));
			break;
		case EDailyChallengeType::PocketNBalls:
			Ch.DisplayText = FString::Printf(TEXT("Pocket %d balls today"), Target);
			break;
		case EDailyChallengeType::PetNCats:
			Ch.DisplayText = FString::Printf(TEXT("Pet %d cats today"), Target);
			break;
		case EDailyChallengeType::WinDrunk:
			Ch.DisplayText = TEXT("Win a match drunk (>50%)");
			break;
		case EDailyChallengeType::WinSober:
			Ch.DisplayText = TEXT("Win a match completely sober");
			break;
		case EDailyChallengeType::WinHardOrAbove:
			Ch.DisplayText = TEXT("Win on Hard or CHAOS difficulty");
			break;
		case EDailyChallengeType::ScoreOverN:
			Ch.DisplayText = FString::Printf(TEXT("Score %d+ points in a match"), Target);
			break;
		case EDailyChallengeType::ComboShot:
			Ch.DisplayText = FString::Printf(TEXT("Land %d combo shot%s (3+ balls)"), Target, Target == 1 ? TEXT("") : TEXT("s"));
			break;
		default: break;
	}
	return Ch;
}

void UDailyChallengeSystem::ProgressType(EDailyChallengeType Type, int32 Amount)
{
	EnsureTodaysChallenges();
	for (FDailyChallenge& Ch : TodaysChallenges)
	{
		if (Ch.bCompleted || Ch.Type != Type) { continue; }
		Ch.Progress = FMath::Min(Ch.Target, Ch.Progress + Amount);
		if (Ch.Progress >= Ch.Target)
		{
			Ch.bCompleted = true;
			OnChallengeCompleted.Broadcast(Ch);
			UE_LOG(LogCatty8, Log, TEXT("Challenge completed: %s"), *Ch.DisplayText);
		}
	}
}

void UDailyChallengeSystem::SetFromProgress(const FDateTime& SavedDate, const TArray<int32>& SavedProgress)
{
	const FDateTime Today = GetTodaysDate();
	// If saved date matches today, restore progress. Otherwise generate fresh.
	if (SavedDate.GetYear() == Today.GetYear()
		&& SavedDate.GetMonth() == Today.GetMonth()
		&& SavedDate.GetDay() == Today.GetDay()
		&& SavedProgress.Num() == 3)
	{
		ChallengesGeneratedFor = Today;
		GenerateChallenges();
		for (int32 i = 0; i < 3 && i < TodaysChallenges.Num(); ++i)
		{
			TodaysChallenges[i].Progress = SavedProgress[i];
			TodaysChallenges[i].bCompleted = SavedProgress[i] >= TodaysChallenges[i].Target;
		}
	}
	else
	{
		EnsureTodaysChallenges();
	}
}

TArray<int32> UDailyChallengeSystem::GetProgressArray() const
{
	TArray<int32> Out;
	for (const FDailyChallenge& Ch : TodaysChallenges) { Out.Add(Ch.Progress); }
	return Out;
}
