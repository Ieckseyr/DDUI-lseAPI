# ddui-lseAPI 接口文档

> 通过 LegacyRemoteCall 导出的表单 API，供 LSE 脚本插件调用。

## 目录

- [调用方式](#调用方式)
- [DDUI_Simple - 按钮菜单](#ddui_simple---按钮菜单)
- [DDUI_Custom - 输入表单](#ddui_custom---输入表单)
- [DDUI_Modal - 双键对话](#ddui_modal---双键对话)
- [DDUI_Intercept - 持久表单](#ddui_intercept---持久表单)
- [DDUI_Raw - 原始表单操作](#ddui_raw---原始表单操作)

---

## 调用方式

所有函数通过 `ll.import(namespace, functionName)` 导入：

```javascript
const create = ll.import("DDUI_Simple", "create");
const formId = create("我的表单");
```

回调通过 `ll.export(callback, namespace, functionName)` 注册，将 namespace 和 functionName 传给 sendTo/sendUpdate。

---

## DDUI_Simple - 按钮菜单

对应 BDS ActionForm (SimpleForm)。

### 函数列表

| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `create` | `title: string` | `int64 formId` | 创建表单，返回 ID |
| `setTitle` | `formId: int64, title: string` | `bool` | 设置标题 |
| `setContent` | `formId: int64, content: string` | `bool` | 设置正文 |
| `appendHeader` | `formId: int64, text: string` | `bool` | 添加标题文本 |
| `appendLabel` | `formId: int64, text: string` | `bool` | 添加文本标签 |
| `appendDivider` | `formId: int64` | `bool` | 添加分割线 |
| `appendButton` | `formId: int64, text: string, imageData: string, imageType: string` | `bool` | 添加按钮 |
| `sendTo` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 发送表单 |
| `sendUpdate` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 动态刷新表单 |
| `destroy` | `formId: int64` | `bool` | 销毁表单 |

### appendButton 参数说明

- `imageData`: 图标路径或 URL，传空字符串表示无图标
- `imageType`: `"path"` (资源包路径) 或 `"url"` (网络图片)，无图标时传空字符串

### 回调签名

```
callback(playerName: string, selection: int)
```

- `selection >= 0`: 被点击的按钮索引（从 0 开始）
- `selection == -1`: 玩家取消（按 ESC）

### 示例

```javascript
const create = ll.import("DDUI_Simple", "create");
const setTitle = ll.import("DDUI_Simple", "setTitle");
const setContent = ll.import("DDUI_Simple", "setContent");
const appendButton = ll.import("DDUI_Simple", "appendButton");
const sendTo = ll.import("DDUI_Simple", "sendTo");
const destroy = ll.import("DDUI_Simple", "destroy");

const formId = create("菜单标题");
setContent(formId, "请选择一个选项");
appendButton(formId, "选项A", "", "");
appendButton(formId, "选项B", "textures/items/diamond", "path");

ll.export((playerName, selection) => {
    if (selection === -1) {
        log("玩家取消了");
    } else {
        log("玩家选择了按钮: " + selection);
    }
    destroy(formId);
}, "MyPlugin", "onSimpleResult");

sendTo(formId, player.realName, "MyPlugin", "onSimpleResult");
```

---

## DDUI_Custom - 输入表单

对应 BDS CustomForm (ModalFormData)。

### 函数列表

| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `create` | `title: string` | `int64 formId` | 创建表单 |
| `setTitle` | `formId: int64, title: string` | `bool` | 设置标题 |
| `setSubmitButton` | `formId: int64, text: string` | `bool` | 设置提交按钮文本 |
| `appendHeader` | `formId: int64, text: string` | `bool` | 添加标题文本 |
| `appendLabel` | `formId: int64, text: string` | `bool` | 添加文本标签 |
| `appendDivider` | `formId: int64` | `bool` | 添加分割线 |
| `appendInput` | `formId, name, text, placeholder, defaultVal, tooltip` | `bool` | 添加文本输入框 |
| `appendToggle` | `formId, name, text, defaultVal: bool, tooltip` | `bool` | 添加开关 |
| `appendDropdown` | `formId, name, text, options: string[], defaultIdx: int, tooltip` | `bool` | 添加下拉框 |
| `appendSlider` | `formId, name, text, min, max, step, defaultVal, tooltip` | `bool` | 添加滑块 |
| `appendStepSlider` | `formId, name, text, steps: string[], defaultIdx: int, tooltip` | `bool` | 添加步进滑块 |
| `sendTo` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 发送表单 |
| `sendUpdate` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 动态刷新表单 |
| `getFormData` | `formId: int64` | `string` | 获取表单 JSON（调试用） |
| `destroy` | `formId: int64` | `bool` | 销毁表单 |

### appendInput 参数

| 参数 | 类型 | 说明 |
|------|------|------|
| `formId` | `int64` | 表单 ID |
| `name` | `string` | 控件标识名（返回值的 key） |
| `text` | `string` | 显示标签 |
| `placeholder` | `string` | 占位提示文本 |
| `defaultVal` | `string` | 默认值 |
| `tooltip` | `string` | 工具提示 |

### appendSlider 参数

| 参数 | 类型 | 说明 |
|------|------|------|
| `formId` | `int64` | 表单 ID |
| `name` | `string` | 控件标识名 |
| `text` | `string` | 显示标签 |
| `min` | `double` | 最小值 |
| `max` | `double` | 最大值 |
| `step` | `double` | 步长，0 表示连续 |
| `defaultVal` | `double` | 默认值 |
| `tooltip` | `string` | 工具提示 |

### 回调签名

```
callback(playerName: string, dataJson: string)
```

- `dataJson` 非空时为 JSON 字符串: `{"name1": value1, "name2": value2, ...}`
  - string 类型控件返回 string
  - toggle 返回 uint64 (0/1)
  - dropdown/stepSlider 返回 uint64 (选中索引)
  - slider 返回 double
- `dataJson` 为空字符串时表示玩家取消

### 示例

```javascript
const create = ll.import("DDUI_Custom", "create");
const appendInput = ll.import("DDUI_Custom", "appendInput");
const appendToggle = ll.import("DDUI_Custom", "appendToggle");
const appendSlider = ll.import("DDUI_Custom", "appendSlider");
const sendTo = ll.import("DDUI_Custom", "sendTo");
const destroy = ll.import("DDUI_Custom", "destroy");

const formId = create("设置");
appendInput(formId, "playerName", "用户名", "输入名称...", "", "");
appendToggle(formId, "particles", "粒子效果", true, "");
appendSlider(formId, "volume", "音量", 0, 100, 5, 50, "");

ll.export((playerName, dataJson) => {
    if (!dataJson) {
        log("玩家取消了");
    } else {
        const data = JSON.parse(dataJson);
        log("用户名: " + data.playerName);
        log("粒子: " + data.particles);
        log("音量: " + data.volume);
    }
    destroy(formId);
}, "MyPlugin", "onCustomResult");

sendTo(formId, player.realName, "MyPlugin", "onCustomResult");
```

---

## DDUI_Modal - 双键对话

对应 BDS ModalForm (MessageBox)。

### 函数列表

| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `create` | `title, content, button1, button2: string` | `int64 formId` | 创建表单 |
| `setTitle` | `formId: int64, title: string` | `bool` | 设置标题 |
| `setContent` | `formId: int64, content: string` | `bool` | 设置正文 |
| `setUpperButton` | `formId: int64, text: string` | `bool` | 设置上方按钮文本 |
| `setLowerButton` | `formId: int64, text: string` | `bool` | 设置下方按钮文本 |
| `sendTo` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 发送表单 |
| `sendUpdate` | `formId: int64, playerName: string, cbNs: string, cbFn: string` | `bool` | 动态刷新表单 |
| `destroy` | `formId: int64` | `bool` | 销毁表单 |

### 回调签名

```
callback(playerName: string, selection: int)
```

- `selection == 1`: 上方按钮
- `selection == 0`: 下方按钮
- `selection == -1`: 取消

### 示例

```javascript
const create = ll.import("DDUI_Modal", "create");
const sendTo = ll.import("DDUI_Modal", "sendTo");
const destroy = ll.import("DDUI_Modal", "destroy");

const formId = create("确认", "确定要删除吗？", "删除", "取消");

ll.export((playerName, selection) => {
    if (selection === 1) log("确认删除");
    else log("已取消");
    destroy(formId);
}, "MyPlugin", "onModalResult");

sendTo(formId, player.realName, "MyPlugin", "onModalResult");
```

---

## DDUI_Intercept - 持久表单

实现"按钮点击后表单不消失"的效果。玩家点击按钮后，DLL 在回调中立即重发同一份表单。

### 函数列表

| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `sendIntercepted` | `playerName, formJSON, cbNs, cbFn: string` | `int64 formId` | 发送持久表单，失败返回 -1 |
| `updateIntercepted` | `playerName: string, formId: int64, newFormJSON: string` | `bool` | 更新表单内容并推送 |
| `closeIntercepted` | `playerName: string, formId: int64` | `bool` | 关闭指定持久表单 |
| `closeAllIntercepted` | `playerName: string` | `bool` | 关闭玩家的所有持久表单 |

### formJSON 格式

标准 BDS SimpleForm JSON：

```json
{
    "type": "form",
    "title": "标题",
    "content": "正文",
    "buttons": [
        { "text": "按钮A" },
        { "text": "按钮B", "image": { "type": "path", "data": "textures/items/diamond" } }
    ]
}
```

### 回调签名

```
callback(playerName: string, formId: int64, responseJson: string)
```

- `responseJson` 为按钮索引字符串: `"0"`, `"1"`, `"2"` ...
- `responseJson == "__canceled__"`: 玩家按 ESC 取消，表单自动销毁

### 工作流程

1. 调用 `sendIntercepted` 发送表单
2. 玩家点击按钮 → 触发回调 → 表单自动重发（不消失）
3. 在回调中处理业务逻辑
4. 需要关闭时调用 `closeIntercepted`
5. 玩家按 ESC 时收到 `__canceled__` 回调，表单自动销毁

### 动态更新

调用 `updateIntercepted` 可以在表单打开期间替换内容，使用 `sendRawUpdate` 推送，保持滚动位置。

### 示例

```javascript
const sendIntercepted = ll.import("DDUI_Intercept", "sendIntercepted");
const closeIntercepted = ll.import("DDUI_Intercept", "closeIntercepted");
const updateIntercepted = ll.import("DDUI_Intercept", "updateIntercepted");

let clickCount = 0;

const formJSON = JSON.stringify({
    type: "form",
    title: "持久菜单",
    content: "点击按钮后表单不会关闭",
    buttons: [
        { text: "计数" },
        { text: "关闭" }
    ]
});

ll.export((playerName, formId, responseJson) => {
    if (responseJson === "__canceled__") {
        log("玩家按ESC关闭");
        return;
    }
    const sel = parseInt(responseJson);
    if (sel === 0) {
        clickCount++;
        log("点击次数: " + clickCount);
    } else if (sel === 1) {
        closeIntercepted(playerName, formId);
        log("手动关闭，总计: " + clickCount);
    }
}, "MyPlugin", "onInterceptResult");

const formId = sendIntercepted(player.realName, formJSON, "MyPlugin", "onInterceptResult");
```

---

## DDUI_Raw - 原始表单操作

直接发送/更新原始表单 JSON，不经过 FormStore 管理。

### 函数列表

| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `sendRawTo` | `playerName, formJSON, cbNs, cbFn: string` | `bool` | 发送原始表单（分配新 formId） |
| `sendRawUpdate` | `playerName, formJSON, cbNs, cbFn: string` | `bool` | 更新已打开的表单（复用 formId，保持滚动位置） |

### 回调签名

```
callback(playerName: string, responseJson: string)
```

- SimpleForm: `responseJson` 为按钮索引字符串 (`"0"`, `"1"` ...)
- CustomForm: `responseJson` 为 JSON 数组 (`"[\"text\", true, 0]"`)
- ModalForm: `responseJson` 为 `"true"` (上方按钮) 或 `"false"` (下方按钮)
- 取消时 `responseJson` 为空字符串

### sendRawUpdate 说明

`sendRawUpdate` 复用当前打开表单的 formId 推送新内容，客户端不会重置滚动位置。这是 `DDUI_Simple.sendUpdate` 的底层实现。

### 示例

```javascript
const sendRawTo = ll.import("DDUI_Raw", "sendRawTo");
const sendRawUpdate = ll.import("DDUI_Raw", "sendRawUpdate");

const formJSON = JSON.stringify({
    type: "form",
    title: "原始表单",
    content: "直接操作 JSON",
    buttons: [{ text: "按钮A" }, { text: "按钮B" }]
});

ll.export((playerName, responseJson) => {
    if (!responseJson) {
        log("取消");
    } else {
        log("响应: " + responseJson);
    }
}, "MyPlugin", "onRawResult");

sendRawTo(player.realName, formJSON, "MyPlugin", "onRawResult");
```

---

## sendUpdate 动态刷新

`sendUpdate` 是 DDUI 的核心特性，允许在表单已打开的情况下替换内容，无需关闭再重开。

适用于所有三种表单类型（Simple/Custom/Modal）。

内部实现优先使用 `DDUI_Raw.sendRawUpdate`（保持滚动位置），回退到 LeviLamina 的 `sendUpdate`。

### 典型用法

```javascript
const create = ll.import("DDUI_Simple", "create");
const setContent = ll.import("DDUI_Simple", "setContent");
const appendButton = ll.import("DDUI_Simple", "appendButton");
const sendTo = ll.import("DDUI_Simple", "sendTo");
const sendUpdate = ll.import("DDUI_Simple", "sendUpdate");
const destroy = ll.import("DDUI_Simple", "destroy");

let count = 0;

function buildForm() {
    const id = create("计时器");
    setContent(id, "已过: " + count + "s");
    appendButton(id, "停止", "", "");
    return id;
}

ll.export((playerName, selection) => {
    log("停止计时");
}, "MyPlugin", "onTimerResult");

let formId = buildForm();
sendTo(formId, player.realName, "MyPlugin", "onTimerResult");

const timer = setInterval(() => {
    count++;
    if (count >= 10) { clearInterval(timer); return; }
    destroy(formId);
    formId = buildForm();
    sendUpdate(formId, player.realName, "MyPlugin", "onTimerResult");
}, 1000);
```
