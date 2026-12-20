#include "tasklist.hpp"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <algorithm>
#include <utility>

/*!
    Constructs an empty task list with the given \a parent.
*/
TaskList::TaskList(QObject* parent)
    : QObject(parent)
{
}

int TaskList::count() const
{
    return static_cast<int>(tasks_.size());
}

int TaskList::remaining() const
{
    return static_cast<int>(std::count_if(tasks_.begin(), tasks_.end(), [](const Task& t) { return !t.done; }));
}

/*!
    Returns the task at zero-based \a index. The index must be in range.
    Copy the task if you need it after editing the list.
*/
const Task& TaskList::at(int index) const
{
    return tasks_.at(index);
}

/*!
    Trims \a title and appends an unfinished task. A blank title leaves
    the list unchanged and emits no signal.
*/
void TaskList::add(const QString& title)
{
    const QString trimmed = title.trimmed();
    if (trimmed.isEmpty()) {
        return;
    }
    tasks_.append(Task {trimmed, false});
    emit changed();
}

/*!
    Removes the task at \a index. An invalid index has no effect.
*/
void TaskList::remove(int index)
{
    if (index < 0 || index >= count()) {
        return;
    }
    tasks_.removeAt(index);
    emit changed();
}

/*!
    Sets the completion state of the task at \a index to \a done.
    An invalid index or an unchanged state emits no signal.
*/
void TaskList::setDone(int index, bool done)
{
    if (index < 0 || index >= count() || tasks_[index].done == done) {
        return;
    }
    tasks_[index].done = done;
    emit changed();
}

/*!
    Removes completed tasks and preserves the order of the remaining rows.
*/
void TaskList::clearDone()
{
    const auto removed = tasks_.removeIf([](const Task& t) { return t.done; });
    if (removed > 0) {
        emit changed();
    }
}

/*!
    Returns a compact JSON array in list order. Each object contains a
    string \c title and a boolean \c done.

    \sa fromJson()
*/
QByteArray TaskList::toJson() const
{
    QJsonArray array;
    for (const Task& task : tasks_) {
        array.append(QJsonObject {{"title", task.title}, {"done", task.done}});
    }
    return QJsonDocument(array).toJson(QJsonDocument::Compact);
}

/*!
    Replaces the list with the tasks in \a json. Returns \c false and
    preserves the list if the input is not an array or any item lacks a
    string title. A missing or non-boolean \c done value defaults to false.

    \sa toJson()
*/
bool TaskList::fromJson(const QByteArray& json)
{
    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isArray()) {
        return false;
    }
    QList<Task> loaded;
    const QJsonArray array = document.array();
    for (const auto& value : array) {
        const QJsonObject object = value.toObject();
        if (!object.value("title").isString()) {
            return false;
        }
        loaded.append(Task {object.value("title").toString(), object.value("done").toBool()});
    }
    tasks_ = std::move(loaded);
    emit changed();
    return true;
}
