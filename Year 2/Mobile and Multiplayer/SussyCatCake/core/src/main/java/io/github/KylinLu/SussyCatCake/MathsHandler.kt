package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.math.Vector2
import kotlin.math.sqrt
import kotlin.math.pow


class MathsHandler {
    fun getDistance(x1: Float, y1: Float, x2: Float, y2: Float): Float {
        return sqrt((x2 - x1).pow(2) + (y2 - y1).pow(2))
    }

    fun getDistance(p1: Vector2, p2: Vector2): Float {
        return sqrt((p2.x - p1.x).pow(2) + (p2.y - p1.y).pow(2))
    }

    fun isNearby(x1: Float, y1: Float, x2: Float, y2: Float): Boolean {
        val x = x1 - x2
        val y = y1 - y2
        return -2 <= x && x <= 2 && -2 <= y && y <= 2
    }

    fun isReachable(x1: Float, y1: Float, x2: Float, y2: Float): Boolean {
        return if (isNearby(x1, x2, y1, y2)) getDistance(x1, x2, y1, y2) <= 1.5f
               else false
    }

    fun isReachable(p1: Vector2, p2: Vector2): Boolean {
        return if (isNearby(p1.x, p1.y, p2.x, p2.y)) getDistance(p1.x, p1.y, p2.x, p2.y) <= 1.5f
        else false
    }
}
