# Wiring

Each LED is driven by one digital pin and returns to ground through a current
limiting resistor.

| LED  | Arduino pin | Resistor | Cathode |
|------|:-----------:|:--------:|:-------:|
| LED1 |      5      |  220 Ω   |   GND   |
| LED2 |      6      |  220 Ω   |   GND   |
| LED3 |      7      |  220 Ω   |   GND   |

Connection per LED:

```
Pin (5/6/7) ──▶│── [220 Ω] ── GND
              LED
```

## Tinkercad

The original circuit (wiring view, schematic, and component list) was built in
Tinkercad:

<https://www.tinkercad.com/things/09KDdXbrKUJ-homework-2?sharecode=y7PGOShIyr1AlVEUJsoGi6FQnXllGRUJcgJ1jxV2WMA>

> To include the schematic in this repo, export the Tinkercad screenshots and
> save them here as `docs/wiring.png` and `docs/schematic.png`, then reference
> them from the README.
