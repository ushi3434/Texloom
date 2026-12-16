# TexLoom

[![CI & Release](https://github.com/ushi3434/Texloom/actions/workflows/ci-release.yml/badge.svg)](https://github.com/ushi3434/Texloom/actions/workflows/ci-release.yml)

> **Note:** 現在開発中（Phase 1: Core 層完成・CLI 実装中）のプロジェクトです。

ゲーム開発・3DCG 制作向けのクロスプラットフォームなテクスチャ変換・チャンネルパッキング／アンパックツールです。
C++23 で構築された単一バイナリの CLI（`texloom`）および Dear ImGui ベースの GUI（`texloom-gui`）を提供します。

## 背景・目的

3D ゲーム開発では、Unreal Engine / Unity / Blender / 自作エンジンといった環境やアセットストア（Fab など）ごとに、**PBR テクスチャのチャンネル規約（ORM / Mask Map 等）やノーマルマップの Y 軸方向（DirectX ⇔ OpenGL）が異なります**。
また、汎用フォーマット（PNG / JPEG）をそのままゲームランタイムで読み込むと、CPU デコード負荷や非圧縮展開による VRAM 消費が課題になりがちです。

TexLoom は、こうした「チャンネル組み替え・反転・フォーマット変換」の定型作業を、高機能だが起動の重い画像編集ソフトを開かずに **軽量・高速な単一バイナリの CLI（自動化・バッチ処理）** と **視覚的に確認できる GUI（プレビュー編集）** の両面から解決することを目的に開発しています。

## 主な活用シーン

- **アセットのチャンネル抽出（アンパック）:** Fab 等の UE 向け ORM マップから、AO / Roughness / Metallic を個別のグレースケール画像として一括抽出する
- **エンジン間のテクスチャ相互変換（パッキング・反転）:** UE (ORM) ⇔ Unity HDRP (Mask Map：Roughness → Smoothness 反転含む) のチャンネル組み替えや、DirectX ⇔ OpenGL 間のノーマルマップ G チャンネル反転を行う
- **アセットパイプラインの自動化:** 外部ランタイム不要の単一バイナリ CLI とプリセット機能により、スクリプト・CI/CD・外部ツールから環境依存なしで安全に一括変換する
- **ゲームランタイム向け最適化と計測（予定）:** PNG / JPEG から GPU 圧縮フォーマット（DDS / KTX2）へ変換し、変換フェーズ別の所要時間やエンジン側のロード時間・VRAM 削減効果を定量的に検証する

## 特徴・予定している機能

- **チャンネルパッキング / アンパック:** Unreal Engine (ORM) や Unity HDRP (Mask Map) 向けのチャンネル抽出・結合
- **ノーマルマップ変換:** DirectX ⇔ OpenGL 間の G チャンネル反転（将来的に BC5 等の B チャンネル再計算にも対応予定）
- **単一バイナリ CLI:** 環境依存なしで動作し、CI/CD やスクリプトからの自動処理に対応
- **リアルタイムプレビュー GUI:** 4×2 入出力スロットによるチャンネル別確認・反転確認（Dear ImGui + OpenGL 3.3）
- **GPU 圧縮フォーマット対応（予定）:** DDS (BC1 / BC5 / BC7) および KTX2 (Basis Universal) 出力とベンチマーク比較

## アーキテクチャ

CLI / GUI から変換コア（`texloom_core`）への一方向依存とし、変換処理を 5 フェーズに分離しています。

```text
texloom (CLI)     ──┐
                    ├──▶ texloom_core (Static Library)
texloom-gui (GUI) ──┘

Read ─▶ Decode ─▶ Transform ─▶ Encode ─▶ Write
```

- **エラーハンドリング:** 例外を Core 外へ漏らさず、C++23 の `std::expected` で構造化エラーを返却
- **データ指向な変換定義:** 解像度やファイルパスに依存しない純粋な `Recipe` 構造体で、パック・アンパック・反転を単一の `transform()` エンジンで処理

## ビルド方法（Windows / MSVC）

Visual Studio 2022（C++23 対応）・CMake・Ninja が必要です。

```cmd
scripts\msvc.cmd cmake --preset release
scripts\msvc.cmd cmake --build --preset release
```

ビルド成果物は `build/release/cli/texloom.exe` および `build/release/gui/texloom-gui.exe` に生成されます。
※ `master` ブランチの最新ビルドは [Releases](https://github.com/ushi3434/Texloom/releases) からもダウンロード可能です。

## ロードマップ

- [x] **Phase 0:** CMake / C++23 開発環境構築、CLI・GUI 雛形、GitHub Actions (CI / Release)
- [ ] **Phase 1:** Core 5 フェーズパイプライン（`Image` / `Recipe` / `transform` / `codec` / `io` / `pipeline` 完了）と CLI MVP（プリセット実行・`--benchmark`）
- [ ] **Phase 2:** エンジン間プリセット（UE ⇔ Unity / Blender）、JSON レシピ、マルチスレッド並列化
- [ ] **Phase 3:** Dear ImGui プレビュー（4×2 スロット＋詳細プレビュー・D&D・書き出し連携）
- [ ] **Phase 4:** DDS (BC1 / BC5 / BC7) / KTX2 (Basis Universal) 対応とパフォーマンス比較

## ライセンス

[MIT License](LICENSE) のもとで公開しています。
