# cclsp MCP Server 安装指南

cclsp 是一个为 Claude Code 提供 LSP（语言服务器协议）能力的 MCP 服务器，支持精确的符号查找定义、查找引用、重命名等语义分析功能，远优于纯文本搜索。

## 前置要求

- Node.js (npm)
- clangd（C/C++ 语言服务器，通常随 LLVM 安装）
- 项目已构建过以生成 `compile_commands.json`

## 安装步骤

### 1. 安装 cclsp

```bash
npm install -g cclsp
```

### 2. 运行 setup 配置

```bash
cclsp setup
```

这会自动在 `~/.claude.json` 中注册 cclsp 为 MCP 服务器。

### 3. 配置 clangd 后端（针对 C++ 项目）

编辑 `~/.config/claude/cclsp.json`：

```json
{
  "servers": [
    {
      "extensions": ["c", "cc", "cpp", "cxx", "h", "hh", "hpp", "hxx"],
      "command": ["clangd", "--compile-commands-dir=build/debug"],
      "rootDir": "."
    }
  ]
}
```

### 4. 确保 compile_commands.json 存在

```bash
cmake --preset debug
```

构建后会在 `build/debug/` 下生成 `compile_commands.json`，clangd 依赖此文件进行语义分析。

## 可用功能

| 功能 | 说明 |
|------|------|
| `find_definition` | 跳转到符号定义 |
| `find_references` | 查找所有引用 |
| `rename_symbol` | 跨文件重命名符号 |
| `get_diagnostics` | 获取编译诊断信息 |
| `get_hover` | 获取类型和文档信息 |
| `find_workspace_symbols` | 全局符号搜索 |
| `find_implementation` | 查找接口实现 |
| `get_incoming_calls` | 查找调用者 |
| `get_outgoing_calls` | 查找被调用的函数 |

## 验证安装

安装完成后重启 Claude Code，使用以下方式验证：

```
> 查找 greet 函数的定义
> 查找 greet 函数的所有引用
```

如果返回了精确的文件位置和行号，说明 cclsp 已正常工作。
