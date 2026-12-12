# SwitchLab · The sleep switch

[Try the live experiment](https://seekeeovo-sketch.github.io/SwitchLab/?pair=1) · [ESP32 sketch](SwitchLab.ino) · [Numerical model](model.js)

**A pulse ends. Why does the circuit remember it?** SwitchLab lets students test a prediction about competing neural populations in a browser and repeat the same experiment using a dial, a button and two LEDs.

## A 30-second experiment

1. Set strength to 0.60 and compare 1.42 with 1.43 model time units.
2. Follow the release markers. The shorter pulse returns to wake and the longer pulse ends in sleep. The difference is tiny at release, then grows as mutual inhibition amplifies it.
3. Try pressing P for the shortest time that flips the state. Export a log to measure your timing error.

The zero-input equations are symmetric. The diagonal separates the two outcomes. A smaller step puts the first sampled crossing at 1.423, so 1.43 is a grid result. The sweep tests 81 amplitudes. Stronger pulses eventually offer diminishing time savings.

## Hardware experiment

[Download the sketch](SwitchLab.ino) and save it in a folder named SwitchLab. The live page includes the pin map, build guide, serial interface and trial log. The board is designed to compute independently. The browser checks the release state sent over USB against a second implementation. Only button timing and dial position come from hardware. Neural activity is simulated throughout.

## Reproduce the software checks

Run from the repository root with C++11 and Node.js.

    c++ -std=c++11 check.cpp -o check
    ./check | node verify.cjs

| Check | Result |
|---|---|
| Strengths × release times | 81 × 401 |
| Disagreements between JavaScript and host-compiled C++ | 0 of 32,481 |
| Maximum absolute activity error | below 2 × 10⁻¹⁵ |
| Maximum finite threshold shift at a tenfold smaller step | 0.009 model time units |

Open index.html directly for offline use. It bundles the application, including copies of the solver and firmware. SwitchLab_Source.zip contains the modular implementation and tests.

## Scope and next test

This AI-assisted educational prototype draws on [Saper, The neurobiology of sleep (2013)](https://pubmed.ncbi.nlm.nih.gov/23385692/). Parameters are illustrative. No human data, treatment or clinical prediction is involved. The computer tests check consistency, not biological validity. The ESP32 build and physical I/O still need bench validation. The next experiment is to record ten near-threshold trials and compare the two LED states with the browser prediction.
