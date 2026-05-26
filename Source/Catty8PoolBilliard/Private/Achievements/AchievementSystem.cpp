// Copyright Catty8 Pool Billiard.

#include "Achievements/AchievementSystem.h"
#include "Catty8PoolBilliard.h"

UAchievementSystem::UAchievementSystem()
{
	BuildDefinitions();
}

void UAchievementSystem::BuildDefinitions()
{
	auto Add = [&](EAchievementId Id, const TCHAR* Title, const TCHAR* Desc, const TCHAR* Emoji)
	{
		FAchievementDef Def;
		Def.Id = Id;
		Def.Title = Title;
		Def.Description = Desc;
		Def.Emoji = Emoji;
		Definitions.Add(Id, Def);
	};

	Add(EAchievementId::FirstSip,      TEXT("First Sip"),       TEXT("Order your first drink."),                   TEXT("🍺"));
	Add(EAchievementId::Lit,           TEXT("Lit"),             TEXT("Hit 100% drunk."),                            TEXT("🥴"));
	Add(EAchievementId::CatWhisperer,  TEXT("Cat Whisperer"),   TEXT("Pet 10 cats over your lifetime."),            TEXT("🐈"));
	Add(EAchievementId::CatCollector,  TEXT("Cat Collector"),   TEXT("Encounter all 5 cats."),                      TEXT("🐱‍👤"));
	Add(EAchievementId::PoolShark,     TEXT("Pool Shark"),      TEXT("Pocket 50 balls over your lifetime."),        TEXT("🎱"));
	Add(EAchievementId::DrunkenMaster, TEXT("Drunken Master"),  TEXT("Win a match while drunk > 75%."),             TEXT("🍷"));
	Add(EAchievementId::SoberEight,    TEXT("Sober Eight"),     TEXT("Win a match without drinking."),              TEXT("☕"));
	Add(EAchievementId::ChaosSurvivor, TEXT("Chaos Survivor"),  TEXT("Win on CHAOS MODE difficulty."),              TEXT("🔥"));
	Add(EAchievementId::JukeboxHero,   TEXT("Jukebox Hero"),    TEXT("Cycle through all 4 jukebox moods."),         TEXT("🎵"));
}

FAchievementDef UAchievementSystem::GetDefinition(EAchievementId Id) const
{
	if (const FAchievementDef* Def = Definitions.Find(Id)) { return *Def; }
	return FAchievementDef();
}

bool UAchievementSystem::Unlock(EAchievementId Id)
{
	if (UnlockedIds.Contains(Id)) { return false; }
	UnlockedIds.Add(Id);
	OnAchievementUnlocked.Broadcast(Id);
	UE_LOG(LogCatty8, Log, TEXT("Achievement unlocked: %s"), *GetDefinition(Id).Title);
	return true;
}

void UAchievementSystem::SetUnlockedFromArray(const TArray<EAchievementId>& Ids)
{
	UnlockedIds.Empty();
	for (EAchievementId Id : Ids) { UnlockedIds.Add(Id); }
}

TArray<EAchievementId> UAchievementSystem::GetUnlockedArray() const
{
	return UnlockedIds.Array();
}
