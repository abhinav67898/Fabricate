#include "Recipes.h"

Recipe getRecipe(Machines type) {
    Recipe recipe;
    switch(type) {
        case Machines::SMELTER:
            recipe.inputs[0].type = Items::IRON;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::MOLTEN_IRON;
            recipe.output.amount = 1;

            recipe.processingTime = 3.0f;
            break;
        
        case Machines::CASTER:
            recipe.inputs[0].type = Items::MOLTEN_IRON;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::IRON_INGOT;
            recipe.output.amount = 1;

            recipe.processingTime = 2.0f;
            break;
                    
        case Machines::ROLLING_MILL:
            recipe.inputs[0].type = Items::IRON_INGOT;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::IRON_PLATE;
            recipe.output.amount = 1;

            recipe.processingTime = 3.0f;
            break;  
                
        case Machines::STAMPING_PRESS:
            recipe.inputs[0].type = Items::IRON_PLATE;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::IRON_DISK;
            recipe.output.amount = 1;

            recipe.processingTime = 2.0f;
            break;
                
        case Machines::LATHE:
            recipe.inputs[0].type = Items::IRON_INGOT;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::IRON_SHAFT;
            recipe.output.amount = 1;

            recipe.processingTime = 4.0f;
            break;
                        
        case Machines::GEAR_HOBBER:
            recipe.inputs[0].type = Items::IRON_DISK;
            recipe.inputs[0].amount = 1;
            
            recipe.output.type = Items::GEAR_WHEEL;
            recipe.output.amount = 1;

            recipe.processingTime = 4.0f;
            break;
                            
        case Machines::ASSEMBLER:
            recipe.inputs[0].type = Items::GEAR_WHEEL;
            recipe.inputs[1].type = Items::IRON_SHAFT;
            recipe.inputs[0].amount = 1;
            recipe.inputs[1].amount = 1;
            
            recipe.output.type = Items::MECHANICAL_UNIT;
            recipe.output.amount = 1;

            recipe.processingTime = 5.0f;
            break;
        
        default:
            break;
    }
    return recipe;
}