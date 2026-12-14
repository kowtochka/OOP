"use strict";

// 1. Светлая и тёмная тема (базовая + localStorage)
const themeButton = document.querySelector("#themeButton");
if (themeButton) {
    document.body.classList.toggle("light", localStorage.getItem("theme") === "light");
    themeButton.addEventListener("click", () => {
        const isLight = document.body.classList.toggle("light");
        localStorage.setItem("theme", isLight ? "light" : "dark");
        showToast(isLight ? "Включена светлая тема" : "Включена тёмная тема");
    });
}

// 2. Уведомления (базовая)
let toastTimer;
function showToast(text) {
    const toast = document.querySelector("#toast");
    if (!toast) return;
    toast.textContent = text;
    toast.hidden = false;
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => {
        toast.hidden = true;
    }, 2000);
}

// 3. Кнопка «Наверх» (базовая)
const toTopBtn = document.querySelector("#toTop");
if (toTopBtn) {
    function updateToTop() {
        toTopBtn.hidden = window.scrollY < 300;
    }
    window.addEventListener("scroll", updateToTop);
    updateToTop();
    toTopBtn.addEventListener("click", () => {
        window.scrollTo({ top: 0, behavior: "smooth" });
    });
}

// 4. Раскрывающийся текст (базовая)
const toggleHintBtn = document.querySelector("#toggleHintBtn");
const hintText = document.querySelector("#hintText");
if (toggleHintBtn && hintText) {
    toggleHintBtn.addEventListener("click", () => {
        const opened = hintText.hidden;
        hintText.hidden = !opened;
        toggleHintBtn.setAttribute("aria-expanded", String(opened));
        toggleHintBtn.textContent = opened ? "Скрыть подсказку" : "Подробнее о кликах";
    });
}

// 5. Кликер, магазин/корзина и избранное (повышенные + localStorage)
const upgrades = [
    { id: 1, title: "Миска с кормом", price: 15, cps: 1, count: 0 },
    { id: 2, title: "Клубок ниток", price: 100, cps: 5, count: 0 },
    { id: 3, title: "Кошачий домик", price: 500, cps: 25, count: 0 },
    { id: 4, title: "Котокафе", price: 2000, cps: 120, count: 0 }
];

let cats = 0;
let totalSpent = 0;
let favorites = [];

try {
    const savedFavs = JSON.parse(localStorage.getItem("catFavorites") || "[]");
    if (Array.isArray(savedFavs)) favorites = savedFavs;
} catch (err) {
    favorites = [];
}

const catsCountEl = document.querySelector("#catsCount");
const cpsCountEl = document.querySelector("#cpsCount");
const totalBoughtEl = document.querySelector("#totalBought");
const totalSpentEl = document.querySelector("#totalSpent");
const clickBtn = document.querySelector("#clickBtn");
const shopListEl = document.querySelector("#shopList");
const favoritesListEl = document.querySelector("#favoritesList");

function getCps() {
    return upgrades.reduce((sum, item) => sum + item.cps * item.count, 0);
}

function getTotalBought() {
    return upgrades.reduce((sum, item) => sum + item.count, 0);
}

function saveFavorites() {
    localStorage.setItem("catFavorites", JSON.stringify(favorites));
}

function toggleFavorite(id) {
    if (favorites.includes(id)) {
        favorites = favorites.filter(itemId => itemId !== id);
        showToast("Убрано из избранного");
    } else {
        favorites.push(id);
        showToast("Добавлено в избранное");
    }
    saveFavorites();
    renderFavorites();
    renderShop();
}

function buyUpgrade(id) {
    const item = upgrades.find(u => u.id === id);
    if (!item) return;

    if (cats < item.price) {
        showToast("Недостаточно котиков");
        return;
    }

    cats -= item.price;
    totalSpent += item.price;
    item.count += 1;
    item.price = Math.round(item.price * 1.15);

    showToast(`Куплено: ${item.title}`);
    renderAll();
}

function renderShop() {
    if (!shopListEl) return;
    shopListEl.innerHTML = "";

    upgrades.forEach(item => {
        const li = document.createElement("li");
        li.className = "shop-item";

        const isFav = favorites.includes(item.id);
        li.innerHTML = `
            <div>
                <strong>${item.title}</strong> (куплено: ${item.count}, +${item.cps}/сек)<br>
                Цена: <span>${item.price}</span>
            </div>
            <div class="shop-actions">
                <button class="btn buy-btn" type="button" ${cats < item.price ? "disabled" : ""}>Купить</button>
                <button class="btn fav-btn" type="button">${isFav ? "★" : "☆"}</button>
            </div>
        `;

        li.querySelector(".buy-btn").addEventListener("click", () => buyUpgrade(item.id));
        li.querySelector(".fav-btn").addEventListener("click", () => toggleFavorite(item.id));
        shopListEl.appendChild(li);
    });
}

function renderFavorites() {
    if (!favoritesListEl) return;
    favoritesListEl.innerHTML = "";

    const favItems = upgrades.filter(item => favorites.includes(item.id));
    if (favItems.length === 0) {
        favoritesListEl.innerHTML = "<li>Пока пусто. Нажми ☆ у улучшения.</li>";
        return;
    }

    favItems.forEach(item => {
        const li = document.createElement("li");
        li.textContent = `${item.title} — ${item.price} котиков`;
        favoritesListEl.appendChild(li);
    });
}

function renderStats() {
    if (catsCountEl) catsCountEl.textContent = String(cats);
    if (cpsCountEl) cpsCountEl.textContent = String(getCps());
    if (totalBoughtEl) totalBoughtEl.textContent = String(getTotalBought());
    if (totalSpentEl) totalSpentEl.textContent = String(totalSpent);
}

function renderAll() {
    renderStats();
    renderShop();
    renderFavorites();
}

if (clickBtn) {
    clickBtn.addEventListener("click", () => {
        cats += 1;
        renderStats();
        renderShop();
    });
}

// Пассивный доход каждую секунду
setInterval(() => {
    const income = getCps();
    if (income > 0) {
        cats += income;
        renderStats();
        renderShop();
    }
}, 1000);

renderAll();