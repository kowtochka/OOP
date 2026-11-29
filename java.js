"use strict";

function sumPrices(list) {
    let sum = 0;
    for (let i = 0; i < list.length; i++) {
        sum += list[i].price;
    }
    return sum;
}

console.log(sumPrices([{ price: 15 }, { price: 100 }]));

const card = {
    title: "Миска с кормом",
    price: 15,
    tags: ["start", "food"],
    author: { name: "Котокликер" },
};

const same = card;
same.title = "Миска с кормом XL";
console.log(card.title);

const shallow = { ...card };
shallow.tags.push("auto");
console.log(card.tags);

const deep = structuredClone(card);
deep.tags.push("rare");
console.log(deep.tags, card.tags);

function Upgrade(title, price) {
    this.title = title;
    this.price = price;
}

Upgrade.prototype.describe = function () {
    return `${this.title}: ${this.price}`;
};

const upgA = new Upgrade("Кошачий домик", 500);
const upgB = new Upgrade("Котокафе", 15000);
console.log(upgA instanceof Upgrade, upgA.describe === upgB.describe);

const show = upgA.describe;
const bound = upgA.describe.bind(upgA);
console.log(bound());

const item = {
    title: "Храм Бастет",
    _price: 400000,
    get priceText() {
        return `${this._price} котиков`;
    },
    set price(value) {
        if (value < 0) {
            throw new Error("Цена не может быть отрицательной");
        }
        this._price = value;
    },
};

Object.defineProperty(item, "id", {
    value: 7,
    writable: false,
    enumerable: true,
});

console.log(item.priceText);
console.log(Object.keys(item));
console.log(Object.values(item));
console.table(Object.entries(item));

const upgrades = [
    { title: "Миска с кормом", tags: ["start", "food"], cps: 1 },
    { title: "Клубок ниток", tags: ["start", "toy"], cps: 5 },
    { title: "Кошачий домик", tags: ["home", "comfort"], cps: 25 },
    { title: "Котокафе", tags: ["city", "food"], cps: 120 },
    { title: "Храм Бастет", tags: ["myth", "comfort"], cps: 800 },
];

const uniqueTags = new Set();
const tagCount = new Map();

for (const entry of upgrades) {
    for (const tag of entry.tags) {
        uniqueTags.add(tag);
        tagCount.set(tag, (tagCount.get(tag) ?? 0) + 1);
    }
}

console.log([...uniqueTags]);

for (const [tag, count] of tagCount) {
    console.log(tag, count);
}

const { title: firstTitle, note = "базовое улучшение", ...restProps } = upgrades[0];
console.log(firstTitle, note, restProps);

const createdAt = new Date("2026-01-15");
console.log(createdAt.toLocaleDateString("ru-RU"));
console.log(Math.floor((Date.now() - createdAt) / 86400000));

const serialized = JSON.stringify(upgrades, null, 2);
const parsed = JSON.parse(serialized);
parsed[0].title = "Изменённое улучшение";
console.log(upgrades[0].title);

function averageOf(list) {
    if (list.length === 0) {
        return 0;
    }
    let sum = 0;
    for (const value of list) {
        sum += value;
    }
    return sum / list.length;
}

console.assert(averageOf([10, 20, 30]) === 20, "ошибка на обычном списке");
console.assert(averageOf([]) === 0, "ошибка на пустом списке");
console.assert(averageOf([42]) === 42, "ошибка на одном элементе");