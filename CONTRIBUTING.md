# 🤝 贡献指南

感谢你对 **qt-makaba** 项目的关注！欢迎任何形式的贡献。

## 📋 目录

- [行为准则](#行为准则)
- [如何贡献](#如何贡献)
- [开发流程](#开发流程)
- [代码规范](#代码规范)
- [提交 PR](#提交-pr)

## 行为准则

请保持友善、尊重和专业的态度。我们致力于为所有人提供开放的协作环境。

## 如何贡献

### 🐛 报告 Bug

1. 确认该 Bug 未被报告过（搜索 [Issues](https://github.com/niezhong2304241115-star/qt-makaba/issues)）
2. 创建新的 Issue，使用 Bug Report 模板
3. 详细描述：
   - 运行环境（OS、Qt 版本、编译器）
   - 复现步骤
   - 期望行为与实际行为
   - 截图或日志（如有）

### 💡 功能建议

1. 提交 Feature Request Issue
2. 清晰描述你需要的功能和使用场景
3. 如可能，提供实现思路参考

### 📖 完善文档

改进 README、代码注释或添加使用教程都很有价值！

### 🔧 提交代码

请看下面的开发流程。

## 开发流程

```bash
# 1. Fork 本仓库
# 2. 克隆到本地
git clone https://github.com/你的用户名/qt-makaba.git
cd qt-makaba

# 3. 创建功能分支
git checkout -b feature/你的功能名

# 4. 修改代码并提交
git add .
git commit -m "feat: 简洁描述你的更改"

# 5. 推送并创建 PR
git push origin feature/你的功能名
```

## 代码规范

### C++ 风格

- 遵循 **Qt Coding Style** 和 **C++17** 标准
- 类名使用 `PascalCase`（如 `Speedometer`, `MainWindow`）
- 函数和变量使用 `camelCase`（如 `updateSpeed()`, `m_currentSpeed`）
- 成员变量前缀用 `m_`（如 `m_speed`, `m_rpm`）

```cpp
// 推荐
class Speedometer : public QWidget {
    Q_OBJECT
public:
    explicit Speedometer(QWidget *parent = nullptr);
    void setSpeed(int speed);

private:
    int m_currentSpeed = 0;
};

// 不推荐
class speedometer : public QWidget {
public:
    void set_speed(int speed);
    int current_speed;
};
```

### 提交信息格式

```
<type>: <简短描述>

<可选详细描述>
```

| Type | 场景 |
|------|------|
| `feat` | 新功能 |
| `fix` | Bug 修复 |
| `docs` | 文档变更 |
| `refactor` | 代码重构 |
| `style` | 代码格式（不影响功能） |
| `perf` | 性能优化 |

## 提交 PR

1. 确保 PR 目标分支为 `main`
2. PR 标题清晰描述变更内容
3. 关联相关的 Issue（如 `Closes #123`）
4. 等待 Code Review

### PR 检查清单

- [ ] 代码编译无警告
- [ ] 新功能有对应测试
- [ ] 文档已更新
- [ ] 提交信息符合规范

---

再次感谢你的贡献！🎉
