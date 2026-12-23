#include "stdafx.h"
#include "net.minecraft.world.level.h"
#include "net.minecraft.world.entity.player.h"
#include "net.minecraft.world.entity.projectile.h"
#include "net.minecraft.world.entity.item.h"
#include "net.minecraft.world.item.enchantment.h"
#include "net.minecraft.world.h"
#include "BowItem.h"
#include "SoundTypes.h"

// sails: added for yeet cheat
extern bool g_yeet;

const wstring BowItem::TEXTURE_PULL[] = {L"bow_pull_0", L"bow_pull_1", L"bow_pull_2"};

BowItem::BowItem(int id) : Item( id )
{
	maxStackSize = 1;
	setMaxDamage(384);

	icons = nullptr;
}

void BowItem::releaseUsing(shared_ptr<ItemInstance> itemInstance, Level *level, shared_ptr<Player> player, int durationLeft)
{
	bool infiniteArrows = player->abilities.instabuild || EnchantmentHelper::getEnchantmentLevel(Enchantment::arrowInfinite->id, itemInstance) > 0;

	if (infiniteArrows || player->inventory->hasResource(Item::arrow_Id))
	{
		int timeHeld = getUseDuration(itemInstance) - durationLeft;
		float pow = timeHeld / static_cast<float>(MAX_DRAW_DURATION);
		pow = ((pow * pow) + pow * 2) / 3;
		if (pow < 0.1) return;
		if (pow > 1) pow = 1;

		// sails: beta arrow speed :p
		shared_ptr<Arrow> arrow = std::make_shared<Arrow>(level, player, pow * 1.0f);
        arrow->setBaseDamage(2.6);
		int damageBonus = EnchantmentHelper::getEnchantmentLevel(Enchantment::arrowBonus->id, itemInstance);
		if (damageBonus > 0)
		{
			arrow->setBaseDamage(arrow->getBaseDamage() + static_cast<double>(damageBonus) * .5 + .5);
		}
		int knockbackBonus = EnchantmentHelper::getEnchantmentLevel(Enchantment::arrowKnockback->id, itemInstance);
		if (knockbackBonus > 0)
		{
			arrow->setKnockback(knockbackBonus);
		}
		if (EnchantmentHelper::getEnchantmentLevel(Enchantment::arrowFire->id, itemInstance) > 0)
		{
			arrow->setOnFire(100);
		}

		level->playEntitySound(player, eSoundType_RANDOM_BOW, 1.0f, 1 / (random->nextFloat() * 0.4f + 1.2f) + pow * 0.5f);

		if (infiniteArrows)
		{
			arrow->pickup = Arrow::PICKUP_CREATIVE_ONLY;
		}
		else
		{
			player->inventory->removeResource(Item::arrow_Id);
		}
		if (!level->isClientSide) level->addEntity(arrow);

		// sails: y33t cheat code
		// spawns two extra arrows whenever u shoot, these cant be picked up in survival
		if (g_yeet && !level->isClientSide)
		{
            float oldRot = player->yRot;

			// -1 is left arrow, 1 is right arrow
            // this value (1/-1) can be changed to shoot a LOT
			// for example: for (int side = -10; side <= 10; side++) will shoot 10 extra arrows on L/R
			for (int side = -1; side <= 1; side += 2)
			{
				// if changing the ammount of arrows, lower 10.0f
				// if you wanna shoot 10 arrows from each side change this num to around 3.0f
                player->yRot = oldRot + side * 10.0f;
                shared_ptr<Arrow> extra = std::make_shared<Arrow>(level, player, pow * 1.0f);
                extra->setBaseDamage(2.6);
                extra->pickup = Arrow::PICKUP_CREATIVE_ONLY;
                level->addEntity(extra);
			}

			player->yRot = oldRot;
		}
	}
}

shared_ptr<ItemInstance> BowItem::useTimeDepleted(shared_ptr<ItemInstance> instance, Level *level, shared_ptr<Player> player)
{
	return instance;
}

int BowItem::getUseDuration(shared_ptr<ItemInstance> itemInstance)
{
	return 20 * 60 * 60;
}

UseAnim BowItem::getUseAnimation(shared_ptr<ItemInstance> itemInstance)
{
	return UseAnim_bow;
}

shared_ptr<ItemInstance> BowItem::use(shared_ptr<ItemInstance> instance, Level *level, shared_ptr<Player> player)
{
	if (player->abilities.instabuild || player->inventory->hasResource(Item::arrow_Id))
	{
		// sails: no bow animation :3
		releaseUsing(instance, level, player, getUseDuration(instance) - MAX_DRAW_DURATION);
	}
	return instance;
}

int BowItem::getEnchantmentValue()
{
	return 1;
}

void BowItem::registerIcons(IconRegister *iconRegister)
{
	Item::registerIcons(iconRegister);

	icons = new Icon *[BOW_ICONS_COUNT];

	for (int i = 0; i < BOW_ICONS_COUNT; i++)
	{
		icons[i] = iconRegister->registerIcon(TEXTURE_PULL[i]);
	}
}

Icon *BowItem::getDrawnIcon(int amount)
{
	return icons[amount];
}