#include "stdafx.h"
#include "net.minecraft.world.entity.player.h"
#include "net.minecraft.world.food.h"
#include "net.minecraft.world.level.h"
#include "net.minecraft.world.effect.h"
#include "net.minecraft.h"
#include "ItemInstance.h"
#include "FoodItem.h"
#include "SoundTypes.h"

// 4J : WESTY : Other award ... eating cooked pork chop.
#include "net.minecraft.stats.h"

// Sails: limit food stacking to 5
int FoodItem::getMaxStackSize() const
{
    if (id == Item::cookie->id)
    {
        return 8; // cookies must always stack to 8
    }
	if (app.GetGameHostOption(eGameHostOption_FoodStacking))
	{
        return 5; // if option is toggled limit stacking to 5
	}
    return 1; // if the option is off your only allowed to stack to 1 :P
}
    
void FoodItem::_init()
{
	// 4J Initialisers
	canAlwaysEat = false;
	effectId = 0;
	effectDurationSeconds = 0;
	effectAmplifier = 0;
	effectProbability = 0.0f;
}

FoodItem::FoodItem(int id, int nutrition, float saturationMod, bool isMeat)
	: Item( id ), nutrition(nutrition), saturationModifier( saturationMod ), m_isMeat( isMeat )
{
	_init();
}

FoodItem::FoodItem(int id, int nutrition, bool isMeat)
	: Item( id ), nutrition(nutrition), saturationModifier( FoodConstants::FOOD_SATURATION_NORMAL ), m_isMeat( isMeat )
{
	_init();
}

shared_ptr<ItemInstance> FoodItem::useTimeDepleted(shared_ptr<ItemInstance> instance, Level *level, shared_ptr<Player> player)
{
	// sails: eat to heal
	// do not eat if we're in creative
	// like... u can, but whats the point?
	if (!player->abilities.instabuild)
	{
        instance->count--;
        player->heal(getNutrition());
	}

	// yes i removed the burp

	addEatEffect(instance, level, player);

	return instance;
}

void FoodItem::addEatEffect(shared_ptr<ItemInstance> instance, Level *level, shared_ptr<Player> player)
{
	if (!level->isClientSide && effectId > 0 && level->random->nextFloat() < effectProbability)
	{
		player->addEffect(new MobEffectInstance(effectId, effectDurationSeconds * SharedConstants::TICKS_PER_SECOND, effectAmplifier));
	}

}

int FoodItem::getUseDuration(shared_ptr<ItemInstance> itemInstance)
{
	return EAT_DURATION;
}

UseAnim FoodItem::getUseAnimation(shared_ptr<ItemInstance> itemInstance)
{
	return UseAnim_eat;
}

shared_ptr<ItemInstance> FoodItem::use(shared_ptr<ItemInstance> instance, Level *level, shared_ptr<Player> player)
{
	// sails: eat to heal
	// removes the eating animation so that you eat instantly 
    useTimeDepleted(instance, level, player);
	return instance;
}

float FoodItem::getSaturationModifier()
{
	return saturationModifier;
}

int FoodItem::getNutrition()
{
	return nutrition;
}

bool FoodItem::isMeat()
{
	return m_isMeat;
}

FoodItem *FoodItem::setEatEffect(int id, int durationInSecods, int amplifier, float effectProbability)
{
	effectId = id;
	effectDurationSeconds = durationInSecods;
	effectAmplifier = amplifier;
	this->effectProbability = effectProbability;
	return this;
}

FoodItem *FoodItem::setCanAlwaysEat()
{
	canAlwaysEat = true;
	return this;
}

// 4J Added
bool FoodItem::canEat(shared_ptr<Player> player)
{
	return player->canEat(canAlwaysEat);
}
