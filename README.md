# DDUI LSE Export

将 Minecraft Bedrock DDUI（数据驱动UI）框架通过 LegacyRemoteCall 导出给 LSE 脚本插件使用。

## 架构

```
LSE 脚本 (JavaScript)
    │  DDUIAPI.js (链式 API 封装)
    │  ll.import() / ll.export()
    ▼
C++ 插件 (ddui-lseAPI.dll)
    │  RemoteCall::exportAs / importAs
    │  ObservableManager (状态管理)
    │  FormManager (表单构建)
    ▼
BDS 表单系统 (JSON 协议)
```

## 导出命名空间

| 命名空间 | 功能 |
|---------|------|
| `DDUI_Observable` | Observable 创建、读写、订阅 |
| `DDUI_CustomForm` | CustomForm 构建与显示 |
| `DDUI_MessageBox` | MessageBox 构建与显示 |

## LSE 用法

```javascript
const { Observable, CustomForm, MessageBox } = require('./DDUIAPI');

// 创建 Observable
const name = Observable.create("Player", { clientWritable: true });
const volume = Observable.create(75, { clientWritable: true });

// 构建表单（链式调用，与 DDUI API 一致）
CustomForm.create(player, "Settings")
    .textField("Name", name)
    .slider("Volume", volume, 0, 100, { step: 5 })
    .button("Save", () => save())
    .closeButton()
    .show()
    .then(() => {
        log(`Name: ${name.getData()}, Volume: ${volume.getData()}`);
    });
```

## 构建

```bash
xmake f -m release
xmake
```

## 依赖

- LeviLamina
- LegacyRemoteCall

## 注意事项

- DDUI 的实时更新特性（表单打开时动态更新内容）依赖 BDS 底层支持，当前通过 Observable 的 `setData()` 触发
- 回调机制通过 `ll.export()` / `RemoteCall::importAs()` 双向桥接实现
- `FormManager.cpp` 中的 `showCustomForm` 需要根据 LeviLamina 实际暴露的表单 API 版本调整
