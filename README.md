# 🌀 Gray-Scott Reaction-Diffusion System
## 蝴蝶效应 · 化学混沌 · 自组织

> "简单的化学反应规则，可以产生复杂的生命图案"
> 初始条件的一个微小变化，截然不同的发展轨迹

## 核心概念

**Gray-Scott 模型** 模拟两种化学物质 A 和 B 的反应扩散过程：
- A: 高浓度（浅色）→ B: 低浓度（深色）
- **化学反应**: A + 2B → 3B （自催化）
- **扩散**: A 和 B 以不同速率扩散
- **feed/kill**: 从外部补充 A，移除 B

## 蝴蝶效应

- **初始种子位置差 1 像素** → 完全不同的图案演化
- **feed rate 差 0.001** → 从斑图→波纹→裂痕的变化
- 典型的**化学反应混沌系统**，介于周期与混沌之间

## 编译运行

```bash
mkdir build && cd build
cmake .. && make
./reaction_diffusion
```

## 操作

| 按键 | 功能 |
|------|------|
| SPACE | 暂停/继续 |
| R | 重置 |
| UP/DOWN | 加速/减速 |
| Q | 退出 |

## 蝴蝶效应案例

相同参数，两个种子位置相差 1 像素：
```
种子1: (400, 300)  → 稳定的波纹图案
种子2: (401, 300)  → 漂移的螺旋图案
```

## 参考

- [Pearson, Complex patterns in a simple system, Science 1993](https://doi.org/10.1126/science.261.5118.189)
- [Reaction-Diffusion Systems - Wolfram](https://www.wolframalpha.com/reaction-diffusion)