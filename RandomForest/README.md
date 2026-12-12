# Random Bonsai — embedded finger classification

Exploratory TinyML experiment separate from the four-sensor robotic hand controller. One 8B graphite flex sensor is moved between the four non-thumb digits. The V3 firmware reads A0 and prints predictions at 115200 baud after command R. It does not actuate servos or identify simultaneous motion of uninstrumented digits.

## Data and results

| Dataset | Samples | Trials | Classes |
|---|---:|---:|---:|
| V1 | 14,424 | 50 | 5 (including rest) |
| V2 raw | 36,139 | 121 | 4 |
| V2 analyzed | 35,840 | 120 | 4 |

One isolated trial was excluded; the remaining session has 30 trials per digit. V3 firmware includes 80 trees, 3,426 packed 7-byte nodes and 80 2-byte roots (24,142 bytes of model arrays, not total compiled flash). It uses nine features and a nominal three-second window.

## Independent offline re-evaluation

A new 80-tree Random Forest using the V3 feature family (depth 6, minimum leaf size 2, seed 42) was evaluated using five stratified folds of whole trials. This is not a reconstruction of the original training run or independent hardware testing.

| Metric | Value |
|---|---:|
| Accuracy | 55.00% (66/120) |
| Macro precision | 53.36% |
| Macro recall | 55.00% |
| Macro F1 | 53.61% |

![Confusion matrix](results/bonsai_confusion.png)

![Example signals](results/bonsai_signals.png)

The operator reported better qualitative performance with V3 than with the neural-network hybrid; no independently verified trial log is available. Sensor wear and mounting variability are possible confounders. Inference latency and peak runtime SRAM have not been measured. Compilation memory reports are now available below.

## Reproduce

Run `pip install numpy pandas matplotlib scikit-learn` and `python evaluate.py`. The original CSV files and existing firmware snapshots are included. The V4 training script is archived with its firmware; it is not the V3 training script.

## Model benchmark and compilation evidence

The benchmark compares 11 classifiers with three feature sets using five-fold stratified trial-level cross-validation (33 configurations). LDA achieved 90/120 correct (75.00%) on the selected feature set. Selection on the same folds may inflate the estimate; independent sessions and physical LDA testing remain pending.

![Model comparison](benchmark/comparison.png)

[Full benchmark CSV](benchmark/comparison.csv) | [LDA metrics](benchmark/best_metrics.csv) | [LDA confusion matrix](benchmark/best_confusion.csv)

| Firmware | Flash (bytes) | Static SRAM (bytes) | Offline accuracy reported |
|---|---:|---:|---:|
| V2 | 17,558 | 436 | 59.17% |
| V3 MAX | 29,934 | 436 | 55.00% |
| V4 HYBRID | 26,990 | 436 | 58.33% |
| V5 LDA | 8,286 | 856 | 75.00% |

Compilation values are operator-provided Arduino IDE logs, not runtime measurements. Available capacities: 32,256 bytes program storage and 2,048 bytes SRAM. V5 saves 21,648 bytes of Flash (72.32% relative to V3). Offline scores use different feature configurations and are not controlled hardware accuracy estimates. V3 performed best qualitatively in hardware; V5 has compiled but has not been physically tested.

[Compilation memory CSV](results/compilation_memory.csv) | [Compilation logs](results/compilation_logs.txt)

To reproduce the exploratory benchmark from this directory:

```sh
pip install -r benchmark/requirements.txt
python benchmark/compare.py
```

The archived firmware files are included unchanged. The exact original V2/V3 training scripts and standalone V5 export script are not available in this package; the benchmark reproduces the LDA evaluation, and V5 contains the exported coefficients. The V4 script generates model arrays, not a complete replacement sketch. No remote commit has been created by preparing this folder.
