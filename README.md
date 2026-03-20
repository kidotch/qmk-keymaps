# qmk-keymaps

自分用のQMKキーマップ設定

## キーボード

- **claw44** (dailycraft/claw44/rev1)

## 使い方

### 1. QMKのセットアップ

```bash
pip install qmk
qmk setup
```

### 2. このリポジトリをクローン

```bash
ghq get github.com/kidotch/qmk-keymaps
# または
git clone https://github.com/kidotch/qmk-keymaps
```

### 3. キーマップをコピー

```bash
cp ~/ghq/github.com/kidotch/qmk-keymaps/claw44/keymap.c \
   ~/qmk_firmware/keyboards/dailycraft/claw44/keymaps/default/keymap.c
```

### 4. ビルド＆書き込み

キーボードをUSBで接続し、リセットボタンを押してからフラッシュ：

```bash
qmk flash -kb dailycraft/claw44/rev1 -km default
```

---

## キーマップ

### サムキー

```
左: LNG_TH, Space(Ctrl), ESC(Lower), Alt
右: BS(GUI),  Enter(Raise), Space(Shift), Del(GUI)
```

| キー | 単押し | 長押し |
|---|---|---|
| 左1 | LNG2（英語） / 長押しでLNG1（日本語） | - |
| 左2 | Space | Ctrl |
| 左3 | ESC | Lowerレイヤー |
| 左4 | Alt | Alt |
| 右1 | Backspace | GUI(Command/Super) |
| 右2 | Enter | Raiseレイヤー |
| 右3 | Space | Shift |
| 右4 | Delete | GUI(Command/Super) |

### レイヤー

| レイヤー | 内容 |
|---|---|
| 0 (QWERTY) | 通常配列 |
| 1 (RAISE) | 記号・矢印キー |
| 2 (LOWER) | 数字・ファンクションキー |

---

## キーマップの更新

設定を変更した後、このリポジトリに反映する：

```bash
cd ~/ghq/github.com/kidotch/qmk-keymaps
cp ~/qmk_firmware/keyboards/dailycraft/claw44/keymaps/default/keymap.c claw44/keymap.c
git add claw44/keymap.c
git commit -m "Update claw44 keymap"
git push
```
