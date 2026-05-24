import pandas as pd
import matplotlib.pyplot as plt
import os

plt.style.use('seaborn-v0_8-darkgrid')
algorithms = ['std_quicksort', 'std_mergesort', 'ternary_quicksort', 'merge_lcp', 'msd_radix_noswitch', 'msd_radix_switch']
colors = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728', '#9467bd', '#8c564b']
markers = ['o', 's', '^', 'D', 'v', '<']

def plot_for_data_type(data_type):
    file = f'results_{data_type}.csv'
    if not os.path.exists(file):
        print(f"Файл {file} не найден. Сначала запустите C++ программу для генерации данных.")
        return

    df = pd.read_csv(file)
    
    plt.figure(figsize=(12, 7))
    for algo, color, marker in zip(algorithms, colors, markers):
        sub = df[df['algorithm'] == algo]
        if not sub.empty:
            plt.plot(sub['size'], sub['time_ms'], label=algo, color=color, marker=marker, linewidth=2, markersize=6)
    plt.xlabel('Количество строк', fontsize=12)
    plt.ylabel('Время (мс)', fontsize=12)
    plt.title(f'Время сортировки - {data_type} данные', fontsize=14)
    plt.legend(fontsize=10)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig(f'time_{data_type}.png', dpi=150)
    plt.close()

    plt.figure(figsize=(12, 7))
    for algo, color, marker in zip(algorithms, colors, markers):
        sub = df[df['algorithm'] == algo]
        if not sub.empty:
            plt.plot(sub['size'], sub['comparisons'], label=algo, color=color, marker=marker, linewidth=2, markersize=6)
    plt.xlabel('Количество строк', fontsize=12)
    plt.ylabel('Количество посимвольных сравнений', fontsize=12)
    plt.title(f'Посимвольные сравнения - {data_type} данные', fontsize=14)
    plt.legend(fontsize=10)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig(f'comps_{data_type}.png', dpi=150)
    plt.close()
    
    print(f"Графики для {data_type} сохранены: time_{data_type}.png, comps_{data_type}.png")

if __name__ == '__main__':
    print("Построение графиков для всех типов данных...")
    for dtype in ['random', 'reversed', 'almost']:
        plot_for_data_type(dtype)
    print("Готово! Графики сохранены в текущей папке.")