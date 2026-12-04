#include "purchase_delegate.h"

#include <QColor>
#include <QDebug>
#include <QLineEdit>
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QStyle>

PurchaseDelegate::PurchaseDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
    qDebug() << "[DELEGATE] создан PurchaseDelegate";
}

QWidget *PurchaseDelegate::createEditor(QWidget *parent,
                                        const QStyleOptionViewItem & /*option*/,
                                        const QModelIndex & /*index*/) const
{
    // View берёт владение редактором и удалит его сам (дерево объектов, ЛР2).
    qDebug() << "[EDITOR] createEditor: открыт QLineEdit для редактирования";
    return new QLineEdit(parent);
}

void PurchaseDelegate::setEditorData(QWidget *editor,
                                     const QModelIndex &index) const
{
    // Кладём текущее значение ячейки в редактор — иначе он откроется пустым.
    const QString value = index.data(Qt::EditRole).toString();
    if (auto *le = qobject_cast<QLineEdit*>(editor)) {
        le->setText(value);
        qDebug() << "[EDITOR] setEditorData:" << value;
    }
}

void PurchaseDelegate::setModelData(QWidget *editor,
                                    QAbstractItemModel *model,
                                    const QModelIndex &index) const
{
    // Пишем результат именно в МОДЕЛЬ: view перерисуется по сигналу dataChanged.
    if (auto *le = qobject_cast<QLineEdit*>(editor)) {
        const QString newValue = le->text().trimmed();
        if (newValue.isEmpty()) {
            qDebug() << "[EDITOR] setModelData: пустой текст — изменение отклонено";
            return;
        }
        model->setData(index, newValue, Qt::EditRole);
        qDebug() << "[EDITOR] setModelData: сохранено в модель:" << newValue;
    }
}

void PurchaseDelegate::updateEditorGeometry(QWidget *editor,
                                            const QStyleOptionViewItem &option,
                                            const QModelIndex & /*index*/) const
{
    // Без этого редактор ляжет в угол окна и покажется, что двойной клик
    // «не работает». Ставим его ровно на ячейку.
    editor->setGeometry(option.rect);
}

void PurchaseDelegate::paint(QPainter *painter,
                             const QStyleOptionViewItem &option,
                             const QModelIndex &index) const
{
    const int gutter = 18;   // ширина левой полосы под маркер

    // 1. Фон выделения на ВСЮ ширину ячейки рисуем сами, чтобы в левой полосе
    //    не осталось щели цвета окна.
    if (option.state & QStyle::State_Selected) {
        painter->save();
        painter->fillRect(option.rect, option.palette.brush(QPalette::Highlight));
        painter->restore();
    }

    // 2. Базовая отрисовка ТЕКСТА в суженном слева rect.
    QStyleOptionViewItem opt = option;   // копия: option приходит const&
    opt.rect.adjust(gutter, 0, 0, 0);
    QStyledItemDelegate::paint(painter, opt, index);

    // 3. Маркер + рамка. Все мутации painter — внутри save()/restore(),
    //    чтобы состояние НЕ утекло на следующую ячейку (view использует один
    //    QPainter для всех строк).
    painter->save();

    const QRect r = option.rect;
    const int dot = 6;
    painter->setRenderHint(QPainter::Antialiasing, true);

    painter->setBrush(option.state & QStyle::State_Selected
                          ? option.palette.color(QPalette::HighlightedText)
                          : QColor("#2ecc71"));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(r.left() + (gutter - dot) / 2,
                         r.center().y() - dot / 2,
                         dot, dot);

    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(QColor(0, 0, 0, 40), 1));
    painter->drawRect(r.adjusted(1, 1, -1, -1));

    painter->restore();

    qDebug() << "[PAINT] ячейка row=" << index.row()
             << " текст=" << index.data(Qt::DisplayRole).toString();
}
