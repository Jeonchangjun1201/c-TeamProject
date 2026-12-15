#include "Game/Domain/StatBuilder.h"

namespace StatBuilder
{
	static void AddBonus(StatSheet& stats, const StatBonus& bonus, float level)
	{
		
		if (bonus.stat == StatId::Count)// Count면 이 칸은 비어 있음 = 스탯을 안 건드림
			return;

		
		if (bonus.flat != 0.f)
			stats.AddFlat(bonus.stat, bonus.flat * level);// flat: 레벨마다 고정값. 예) Damage +5, 3레벨 -> +15

		
		if (bonus.percent != 0.f)
			stats.AddPercent(bonus.stat, bonus.percent * level);// percent: 레벨마다 %. 예) +0.08, 3레벨 -> +0.24
	}

	//게임 시작시 호출되어서 현재 스킬 스탯과 해금 여부를 반영해주는 함수
	BuiltStats Build(const std::array<int, UPGRADE_COUNT>& levels)// levels: UpgradeTree가 가진 스킬별 현재 레벨 배열
	{
		BuiltStats out; // stats(수치) + features(스킬 해금 여부를 스위치 처럼 on/off 하는 클래스) 을 합친 구조체
		
		for (const UpgradeDef& def : UPGRADE_TABLE)// 테이블에 정의된 스킬을 전부 순환하면서
		{
			const int level = levels[ToIndex(def.id)];// 이 스킬을 몇 레벨 찍었는지

			
			if (level <= 0)// 0이면 아직 안 삼 → 보너스·기능 없음
				continue;

			// 한 스킬이 스탯을 최대 2종류까지 줄 수 있도록 bonus2까지 만들어뒀음 ( CritChance + CritMult 등 )
			AddBonus(out.stats, def.bonus1, static_cast<float>(level));
			AddBonus(out.stats, def.bonus2, static_cast<float>(level));

			// 수치 말고 "기능 해금"이면 Feature 플래그 on (예: LaserBeam)
			if (def.feature != FeatureId::Count)
				out.features.Set(def.feature, true);
		}
		
		out.stats.Bake(); // 쌓아 둔 flat과 percent를 (base + flat) * (1 + percent) 공식으로 계산하여 최종 값을 계산함
		return out; // 모든 값을 담은 BuiltStats 구조체를 반환
	}
}
