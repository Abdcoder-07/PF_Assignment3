#include <stdio.h>

void simulateFuel(int fuel, int use, int regen, int solar, int planet, int total) {
    static int visited = 1;

    if (planet == 0) {
        printf("Journey Completed\n");
        return;
    }
    if (fuel <= 0) {
        printf("Fuel Exhausted\n");
        return;
    }

    fuel -= use;
    fuel += regen;

    if (visited % 4 == 0)
        fuel += solar;

    if (fuel <= 0) {
        printf("Planet %d: Fuel Remaining 0\n", visited);
        printf("Fuel Exhausted\n");
        return;
    }

    printf("Planet %d: Fuel Remaining %d\n", visited, fuel);

    visited++;
    simulateFuel(fuel, use, regen, solar, planet - 1, total);
}

int main() {
    int fuel, burn, gain, solarBonus, planets;

    printf("Enter Total Fuel: ");
    scanf("%d", &fuel);

    printf("Enter Fuel Consumed at Each Stop: ");
    scanf("%d", &burn);

    printf("Enter Recharge Amount: ");
    scanf("%d", &gain);

    printf("Enter Solar Bonus Amount: ");
    scanf("%d", &solarBonus);

    printf("Enter Total Planets: ");
    scanf("%d", &planets);

    simulateFuel(fuel, burn, gain, solarBonus, planets, planets);

    return 0;
}
