# TexLoom

[![CI & Release](https://github.com/ushi3434/Texloom/actions/workflows/ci-release.yml/badge.svg)](https://github.com/ushi3434/Texloom/actions/workflows/ci-release.yml)

> **Note:** 現在開発中（Phase 1: Core 層完成・CLI 実装中）のプロジェクトです。

ゲーム開発・3DCG 制作向けのクロスプラットフォームなテクスチャ変換・チャンネルパッキング／アンパックツールです。
C++23 で構築された単一バイナリの CLI（`texloom`）および Dear ImGui ベースの GUI（`texloom-gui`）を提供します。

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
