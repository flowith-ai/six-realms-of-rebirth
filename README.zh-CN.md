# 六道轮回 · 生灭

[English](README.md) · [看中英原片](https://github.com/flowith-ai/six-realms-of-rebirth/releases/tag/v1.0.0) · [领取页](https://flowith-ai.github.io/six-realms-of-rebirth/)

![死主抱轮](docs/assets/wheel.jpg)

**60 秒，1,800 帧，2048 × 858，一镜到底。** 死主怀中莲瓣洞开。镜头在须弥山寺前稍停，沿瀑布俯冲，掠过罗睺、雨城、鱼群、饥火与业锁。六道缩成一轮，下一次生灭开始。

## 把一念写进六道

**[在 Flowith 做《六道轮回》同款](https://flowith.io/community/six-realms-of-rebirth?utm_source=github&utm_medium=readme&utm_campaign=six_realms)**

想给母亲祈安，可以从山上的钟声写起。到人间时，檐下给她留一盏灯。第七行，用来落款。

Flowith 把 Agent、模型、项目文件和算力放在同一张画布里。社区模板保留原片和 Seed Audio 1.5 原声，省下重算整条镜头的时间和费用。可在付费方案中查看报价，确认后制作。默认用英文原片，两种题字都保留 **flowith.io** 轮心。

## 本地导出

需要 Python 3.9 以上版本、带 libx264 的 FFmpeg 和 ffprobe。Linux 中文字体可选 fonts-noto-cjk，也可用 `--font` 指定本地字体。

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r requirements.txt
python render.py --lang zh --out chinese
python render.py --lang zh --lines examples/prayer.zh.txt --out prayer
python render.py --lang en --lines examples/vows.json --out english
```

[输入示例](examples/)支持 TXT、CSV、JSON。按天道、阿修罗道、人间道、畜生道、饿鬼道、地狱道，各写一句。第七句落款可选。每次导出 MP4、七幕对照图、字幕和时间表。无自定义文字时直接交付对应的发行版。下载区另保留中文 floflo.me 与英文 flowith.io 两份原始高码率母版。

## 源码

- [原生 3D 渲染器](engine/README.md)包含死主、罗睺、须弥山、光照、水面和轮心开合。重建三维世界需自备模型和材质数据。
- [摄影机轨迹](camera/camera.csv)含衔接下一轮的第 1,801 个采样点。[俯冲曲线](camera/descent.h)只在须弥山生效。
- [题字程序](kit/lettering.py)直接在原片无题字发行版上排字，不需要本地 3D 环境。[Skill](skills/six-realms-of-rebirth/SKILL.md)可交给 Agent 使用。

原创代码采用 [MIT](LICENSE) 许可。成片、音乐和画面中的第三方作品另有授权条件，请保留[署名和改作记录](CREDITS.md)。
