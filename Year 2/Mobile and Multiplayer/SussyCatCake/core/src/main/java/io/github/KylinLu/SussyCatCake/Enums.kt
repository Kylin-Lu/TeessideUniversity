package io.github.KylinLu.SussyCatCake

enum class Actions(val id: Byte) {
    NONE(0), INTERACT(1), SKILL(2), DEAD(3);
    companion object { fun fromId(id: Byte) = entries.first { it.id == id }}
}
enum class Identity(val id: Byte) {
    NONE(-1),
    SesameCake(0),
//    Troublemaker(1),  // not available
    PureSugarChild(2),
    WisteriaCake(3),
    LuckySnack(4),
    ShaderCake(5);
//    Lambda(6);  // not available
    companion object { fun fromId(id: Byte) = entries.first { it.id == id }}
}
