# ddui-lseAPI

将 LeviLamina 的 `ll::form` 表单 API 通过 LegacyRemoteCall 导出，供 LSE 脚本插件使用。

## 功能

- SimpleForm / CustomForm / ModalForm 完整表单支持
- `sendUpdate` 动态刷新已打开的表单（不关闭重开）
- `sendRawTo` / `sendRawUpdate` 原始表单 JSON 操作
- InterceptedForm 持久表单（按钮点击后表单不消失）

## 导出命名空间

| 命名空间 | 功能 |
|---------|------|
| `DDUI_Simple` | 按钮菜单 (ActionForm) |
| `DDUI_Custom` | 输入表单 |
| `DDUI_Modal` | 双键对话 (MessageBox) |
| `DDUI_Intercept` | 持久表单 |
| `DDUI_Raw` | 原始表单 JSON 操作 |

## 安装

1. 将 `ddui-lseAPI.dll` 和 `manifest.json` 放入 BDS 的 `plugins/ddui-lseAPI/` 目录
2. 确保已安装 LeviLamina 1.9.5+ 和 LegacyRemoteCall

## 构建

```bash
xmake f -m release
xmake
```

产物在 `bin/ddui-lseAPI/` 目录。

## 依赖

- LeviLamina 1.9.5+
- LegacyRemoteCall

## API 文档

参见 [API.md](API.md)

## 许可证

MIT License
