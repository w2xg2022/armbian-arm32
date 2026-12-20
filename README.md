# w2xg2022 / armbian-arm32

🔧 个人云编译仓库 ｜ 姊妹仓：[Armbian arm64（本账号）](https://github.com/w2xg2022/armbian)

本仓库 fork 自 [armbian/build](https://github.com/armbian/build)，专门为 **32 位 ARM（armhf）** 电视盒子 / 开发板适配并云编译 Armbian 固件。

板级配置、内核补丁、设备树与自家 workflow 均保留在本 fork；适配成果不向上游 `armbian/build` 提 Pull Request。研发适配统一在 `dev` 分支进行，编出固件在板上验证稳定后，再同步回 `main`（`main` 可被他人 Fork）。

- 📦 固件下载：[Releases](https://github.com/w2xg2022/armbian-arm32/releases)（各机型对应的 Release 见下表「固件」列）
- 🐧 内核：上游 mainline（无独立内核 fork），按板卡走 `current` 冻结版本
- 🗄️ 64 位设备：见姊妹仓 [w2xg2022/armbian](https://github.com/w2xg2022/armbian)

## 已适配型号

<table>
<thead>
<tr>
<th nowrap>品牌</th><th nowrap>型号</th><th nowrap>芯片</th><th nowrap>容量</th><th nowrap>机型代号</th><th nowrap>固件</th><th>备注</th>
</tr>
</thead>
<tbody>
<tr>
<td nowrap>Digital Reflection</td><td nowrap>DR-RK3288</td><td nowrap>RK3288（4×Cortex-A17）</td><td nowrap>2GB</td><td nowrap><code>rk3288-digital-reflection</code></td><td nowrap><a href="https://github.com/w2xg2022/armbian-arm32/releases/latest">Releases</a><br>（trixie）</td><td nowrap>`current` 冻结版；早期适配，板上状态需自行验证</td>
</tr>
<tr>
<td nowrap>M950</td><td nowrap>S805-M950 HDMI 游戏棒</td><td nowrap>S805 / meson8b（4×Cortex-A5）</td><td nowrap>1GB</td><td nowrap><code>s805-m950</code></td><td nowrap><a href="https://github.com/w2xg2022/armbian-arm32/releases/latest">Releases</a><br>（trixie）</td><td nowrap>`current` 6.12.28 冻结；initramfs 交棒修法已固化进 BSP；meson8b HDMI 在主线内核未支援，无显示输出，网络 / SSH 待板上验证</td>
</tr>
</tbody>
</table>

注：本仓库只服务 32 位（armhf）设备。64 位（arm64）芯片请走姊妹仓 [w2xg2022/armbian](https://github.com/w2xg2022/armbian)。

## 如何获取固件

### 方法一：直接下载（普通用户推荐）

到 Releases（见上表「固件」列）下载文件名含对应机型代号（见上表「机型代号」列）的 `.img.gz`，再按烧录方式选择：

- 烧录到 U 盘 / TF 卡：直接用 [Rufus](https://rufus.ie/) 选择 `.img.gz` 写入，**不需要解压**。
- 烧录到 eMMC：需要**先解压**得到 `.img`，再用对应刷机工具写入。

### 方法二：云编译（GitHub Actions）

> ⚠️ 此方式面向维护者 / 想自行编译的人。GitHub 不允许在他人仓库触发 Actions，所以你需要先把本仓库 Fork 到自己的账号，在你自己的 Fork 里运行（只想要现成固件，请用方法一）。

本仓有三支独立 workflow，均在本 fork 框架树内编译（上游 `action.yml` 会去拉 `armbian/build`，用不到本仓库的板卡与补丁）：

| Workflow | 指令 | 产物 |
| --- | --- | --- |
| `build-kernel.yml`（Build Kernel armhf） | `compile.sh kernel` | 内核 deb（`linux-image` / `linux-dtb` / `linux-headers`） |
| `build-userspace.yml`（Build Userspace armhf rootfs） | `compile.sh rootfs` | 用户空间 rootfs 缓存 `cache/rootfs/*.tar.zst` |
| `build-firmware.yml`（Build Firmware armhf image） | `compile.sh build` | 完整镜像 `output/images/*.img.gz`＋sha，成功后自动发布正式 Release |

在自己 Fork 的 Actions 页面手动触发，或用 `gh` 命令行（把 `<你的账号>` 换成你的 GitHub 账号）打包完整固件：

```bash
gh workflow run build-firmware.yml --repo <你的账号>/armbian-arm32 \
  -f board=s805-m950 -f branch=current -f release=trixie \
  -f ui=minimal -f compress=gz -f ref=dev
```

- `board` 选机型代号（见上表「机型代号」列）；`branch` 是内核分支（`current` / `edge`）；`release` 选用户空间（`trixie` / `bookworm` / `noble`）；`ui` 选 `minimal`（精简）或 `server`（完整命令行）；`compress` 选 `gz` / `xz` / `zst`。
- `ref` 是拉取的仓库分支：研发适配在 `dev` 进行，验证稳定后才同步回 `main`。
- kernel / userspace 产物放 Actions artifact（保留 14 天）；firmware 除 artifact 外，按 `Armbian32_<release>_armhf_<ui>_<YYYY.MM>` tag 发布到正式 Release，同 tag 重编覆盖资产。
- 新增板卡时，把板卡 ID 同步加进三支 workflow 的 `board` 下拉选项。

### 方法三：git 到本地编译（在 Ubuntu 22.04 / 24.04，x86 或 arm64）

```bash
git clone https://github.com/w2xg2022/armbian-arm32.git
cd armbian-arm32

# 安装编译依赖
sudo env ALLOW_ROOT=yes ./compile.sh requirements

# 打包固件，<机型代号> 见上表
sudo ./compile.sh build \
  BOARD=<机型代号> BRANCH=current RELEASE=trixie \
  BUILD_MINIMAL=yes BUILD_DESKTOP=no KERNEL_CONFIGURE=no KERNEL_BTF=no \
  NETWORKING_STACK=network-manager PREFER_DOCKER=no
```

本地编译的板级变量、瘦身清单、U-Boot / 设备树踩坑记录等维护细节留存在仓库外的交接文档；上游框架说明见 [armbian/build](https://github.com/armbian/build)。

## 如何适配一块新板子

1. 在 `config/boards/<机型代号>.tvb` 增加板级配置（板名、SoC 家族、dtb、内核分支等）；
2. 在 `patch/kernel/archive/<家族>-<版本>/` 加入该板设备树 `.dts`（必要时加内核补丁）；需要单独引导配置时，在 `config/bootenv/<机型代号>.txt` 指定 dtb；
3. 板级 BSP（初始化脚本、u-boot blob、initramfs 钩子等）放到 `packages/bsp/<机型代号>/`；
4. 把机型代号加入三支 workflow 的 `board` 下拉；
5. 适配在 `dev` 分支进行，编出固件在板上验证稳定后，再同步回 `main`。

---

本仓库基于 [armbian/build](https://github.com/armbian/build)（GPL-2.0），感谢 Armbian 上游及 unifreq 等贡献者。
