import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

# ============================================
# CREATE OUTPUT FOLDER
# ============================================
output_folder = 'performance_graphs'
if not os.path.exists(output_folder):
    os.makedirs(output_folder)
    print(f"✓ Created folder: {output_folder}/")
else:
    print(f"✓ Using existing folder: {output_folder}/")

# Read the CSV
df = pd.read_csv('performance_metrics.csv')

print("\nData loaded successfully!")
print(df.head(20))

# Set style and configure matplotlib to avoid memory errors
plt.style.use('seaborn-v0_8-darkgrid')
colors = ['#3498db', '#e74c3c']  # Blue for BST, Red for Treap

# Set matplotlib backend to avoid memory issues
import matplotlib
matplotlib.use('Agg')  # Use non-interactive backend

# ============================================
# Figure 1: Operation Time Comparison (Bar Chart)
# ============================================
fig, ax = plt.subplots(figsize=(12, 6))

total_metrics = df[df['Metric'].str.contains('Total', na=False)]
print(f"\nFound {len(total_metrics)} total metrics")

operations = []
bst_times = []
treap_times = []

for _, row in total_metrics.iterrows():
    metric_name = row['Metric'].replace('Total ', '').replace(' (ms)', '')
    operations.append(metric_name)
    bst_times.append(row['BST'])
    treap_times.append(row['Treap'])

bst_times = np.array(bst_times)
treap_times = np.array(treap_times)

x = np.arange(len(operations))
width = 0.35

bars1 = ax.bar(x - width/2, bst_times, width, label='BST', color=colors[0], edgecolor='black', linewidth=1.2)
bars2 = ax.bar(x + width/2, treap_times, width, label='Treap', color=colors[1], edgecolor='black', linewidth=1.2)

ax.set_xlabel('Operations', fontsize=13, fontweight='bold')
ax.set_ylabel('Time (milliseconds)', fontsize=13, fontweight='bold')
ax.set_title('Total Operation Time Comparison: BST vs Treap', fontsize=15, fontweight='bold', pad=20)
ax.set_xticks(x)
ax.set_xticklabels(operations, rotation=15, ha='right', fontsize=10)
ax.legend(fontsize=11, loc='upper left')
ax.grid(axis='y', alpha=0.3, linestyle='--')

for bars in [bars1, bars2]:
    for bar in bars:
        height = bar.get_height()
        if height > 0:
            ax.text(bar.get_x() + bar.get_width()/2., height,
                    f'{height:.2f}',
                    ha='center', va='bottom', fontsize=8, fontweight='bold')

plt.subplots_adjust(left=0.1, right=0.95, top=0.92, bottom=0.15)
plt.savefig(f'{output_folder}/operation_time_comparison.png', dpi=150, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/operation_time_comparison.png")
plt.close()

# ============================================
# Figure 2: Average Operation Time Comparison
# ============================================
fig, ax = plt.subplots(figsize=(12, 6))

avg_metrics = df[df['Metric'].str.contains('Avg', na=False)]
avg_operations = []
avg_bst_times = []
avg_treap_times = []

for _, row in avg_metrics.iterrows():
    metric_name = row['Metric'].replace('Avg ', '').replace(' (ms)', '')
    avg_operations.append(metric_name)
    avg_bst_times.append(row['BST'])
    avg_treap_times.append(row['Treap'])

avg_bst_times = np.array(avg_bst_times)
avg_treap_times = np.array(avg_treap_times)

x = np.arange(len(avg_operations))
bars1 = ax.bar(x - width/2, avg_bst_times, width, label='BST', color=colors[0], edgecolor='black', linewidth=1.2)
bars2 = ax.bar(x + width/2, avg_treap_times, width, label='Treap', color=colors[1], edgecolor='black', linewidth=1.2)

ax.set_xlabel('Operations', fontsize=13, fontweight='bold')
ax.set_ylabel('Average Time (milliseconds)', fontsize=13, fontweight='bold')
ax.set_title('Average Operation Time Comparison: BST vs Treap', fontsize=15, fontweight='bold', pad=20)
ax.set_xticks(x)
ax.set_xticklabels(avg_operations, rotation=15, ha='right', fontsize=10)
ax.legend(fontsize=11)
ax.grid(axis='y', alpha=0.3, linestyle='--')

for bars in [bars1, bars2]:
    for bar in bars:
        height = bar.get_height()
        if height > 0:
            ax.text(bar.get_x() + bar.get_width()/2., height,
                    f'{height:.4f}',
                    ha='center', va='bottom', fontsize=8, fontweight='bold')

plt.subplots_adjust(left=0.1, right=0.95, top=0.92, bottom=0.15)
plt.savefig(f'{output_folder}/average_time_comparison.png', dpi=150, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/average_time_comparison.png")
plt.close()

# ============================================
# Figure 3: Tree Height Comparison
# ============================================
fig, ax = plt.subplots(figsize=(9, 6))

heights = df[df['Metric'] == 'Tree Height'][['BST', 'Treap']].values[0]
optimal_height = df[df['Metric'] == 'Optimal Height']['BST'].values[0]

categories = ['BST', 'Treap', 'Optimal']
values = [int(heights[0]), int(heights[1]), int(optimal_height)]
colors_height = ['#3498db', '#e74c3c', '#2ecc71']

bars = ax.bar(categories, values, color=colors_height, edgecolor='black', linewidth=2, width=0.6)

ax.set_ylabel('Height', fontsize=13, fontweight='bold')
ax.set_title('Tree Height Comparison', fontsize=15, fontweight='bold', pad=20)
ax.grid(axis='y', alpha=0.3, linestyle='--')

for bar in bars:
    height = bar.get_height()
    ax.text(bar.get_x() + bar.get_width()/2., height,
            f'{int(height)}',
            ha='center', va='bottom', fontsize=13, fontweight='bold')

plt.subplots_adjust(left=0.12, right=0.95, top=0.92, bottom=0.1)
plt.savefig(f'{output_folder}/tree_height_comparison.png', dpi=150, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/tree_height_comparison.png")
plt.close()

# ============================================
# Figure 4: Balance Factor Comparison
# ============================================
fig, ax = plt.subplots(figsize=(9, 6))

balance_factors = df[df['Metric'] == 'Balance Factor'][['BST', 'Treap']].values[0]

categories = ['BST', 'Treap']
values = balance_factors

bars = ax.bar(categories, values, color=colors, edgecolor='black', linewidth=2, width=0.5)
ax.axhline(y=1.0, color='green', linestyle='--', linewidth=2, label='Perfect Balance')

ax.set_ylabel('Balance Factor (Height / Optimal)', fontsize=13, fontweight='bold')
ax.set_title('Tree Balance Factor Comparison\n(Lower is Better)', fontsize=15, fontweight='bold', pad=20)
ax.grid(axis='y', alpha=0.3, linestyle='--')
ax.legend(fontsize=11)

for bar in bars:
    height = bar.get_height()
    ax.text(bar.get_x() + bar.get_width()/2., height,
            f'{height:.2f}',
            ha='center', va='bottom', fontsize=13, fontweight='bold')

plt.subplots_adjust(left=0.12, right=0.95, top=0.90, bottom=0.1)
plt.savefig(f'{output_folder}/balance_factor_comparison.png', dpi=150, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/balance_factor_comparison.png")
plt.close()

# ============================================
# Figure 5: Rotation Count (Treap Only)
# ============================================
fig, ax = plt.subplots(figsize=(7, 6))

rotations = df[df['Metric'] == 'Number of Rotations']['Treap'].values[0]

ax.bar(['Treap Rotations'], [rotations], color='#e74c3c', edgecolor='black', linewidth=2, width=0.4)
ax.set_ylabel('Number of Rotations', fontsize=13, fontweight='bold')
ax.set_title('Treap Rotation Count During Construction', fontsize=15, fontweight='bold', pad=20)
ax.grid(axis='y', alpha=0.3, linestyle='--')

ax.text(0, rotations, f'{int(rotations)}', ha='center', va='bottom', fontsize=13, fontweight='bold')

plt.subplots_adjust(left=0.15, right=0.95, top=0.92, bottom=0.1)
plt.savefig(f'{output_folder}/rotation_count.png', dpi=150, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/rotation_count.png")
plt.close()

# ============================================
# Figure 6: Performance Speedup Analysis
# ============================================
if len(bst_times) > 0 and len(treap_times) > 0:
    fig, ax = plt.subplots(figsize=(10, 6))

    speedups = bst_times / (treap_times + 1e-10)

    colors_speedup = ['green' if s > 1 else 'red' for s in speedups]
    bars = ax.barh(operations, speedups, color=colors_speedup, edgecolor='black', linewidth=1.5)
    ax.axvline(x=1, color='black', linestyle='--', linewidth=2.5, label='Equal Performance', zorder=0)

    ax.set_xlabel('Speedup Factor (BST time / Treap time)', fontsize=12, fontweight='bold')
    ax.set_title('Performance Speedup Analysis\n(Values > 1 mean Treap is faster)', fontsize=14, fontweight='bold', pad=20)
    ax.set_xscale('log')
    ax.legend(fontsize=10)
    ax.grid(axis='x', alpha=0.3, linestyle='--')

    for i, (op, speedup) in enumerate(zip(operations, speedups)):
        if speedup > 1:
            label = f'Treap {speedup:.1f}x faster'
            color = 'green'
        else:
            label = f'BST {1/speedup:.1f}x faster'
            color = 'red'
        ax.text(speedup, i, f'  {label}', va='center', fontsize=9, color=color, fontweight='bold')

    plt.subplots_adjust(left=0.2, right=0.95, top=0.90, bottom=0.1)
    plt.savefig(f'{output_folder}/performance_speedup.png', dpi=150, bbox_inches='tight')
    print(f"✓ Saved: {output_folder}/performance_speedup.png")
    plt.close()

# ============================================
# Figure 7: Comprehensive Dashboard (REDUCED SIZE)
# ============================================
fig = plt.figure(figsize=(14, 10))  # Reduced from 18x12
gs = fig.add_gridspec(3, 2, hspace=0.4, wspace=0.35)

# Subplot 1: Total Operation Times
ax1 = fig.add_subplot(gs[0, :])
x_pos = np.arange(len(operations))
ax1.bar(x_pos - width/2, bst_times, width, label='BST', color=colors[0], edgecolor='black')
ax1.bar(x_pos + width/2, treap_times, width, label='Treap', color=colors[1], edgecolor='black')
ax1.set_ylabel('Time (ms)', fontweight='bold', fontsize=10)
ax1.set_title('Total Operation Time Comparison', fontsize=12, fontweight='bold')
ax1.set_xticks(x_pos)
ax1.set_xticklabels(operations, rotation=15, ha='right', fontsize=9)
ax1.legend(fontsize=9)
ax1.grid(axis='y', alpha=0.3)

# Subplot 2: Tree Heights
ax2 = fig.add_subplot(gs[1, 0])
ax2.bar(['BST', 'Treap', 'Optimal'], [values[0], values[1], values[2]], 
        color=['#3498db', '#e74c3c', '#2ecc71'], edgecolor='black')
ax2.set_ylabel('Height', fontweight='bold', fontsize=10)
ax2.set_title('Tree Height Comparison', fontsize=12, fontweight='bold')
ax2.grid(axis='y', alpha=0.3)
for i, v in enumerate([values[0], values[1], values[2]]):
    ax2.text(i, v, str(v), ha='center', va='bottom', fontweight='bold', fontsize=9)

# Subplot 3: Balance Factors
ax3 = fig.add_subplot(gs[1, 1])
ax3.bar(['BST', 'Treap'], balance_factors, color=colors, edgecolor='black')
ax3.axhline(y=1.0, color='green', linestyle='--', linewidth=2, label='Perfect')
ax3.set_ylabel('Balance Factor', fontweight='bold', fontsize=10)
ax3.set_title('Balance Factor Comparison', fontsize=12, fontweight='bold')
ax3.grid(axis='y', alpha=0.3)
ax3.legend(fontsize=8)

# Subplot 4: Operation Winner Pie Chart
ax4 = fig.add_subplot(gs[2, 0])
if len(bst_times) > 0:
    wins = [sum(bst_times < treap_times), sum(treap_times < bst_times)]
    labels = [f'BST ({wins[0]})', f'Treap ({wins[1]})']
    ax4.pie(wins, labels=labels, colors=colors, autopct='%1.0f%%',
            startangle=90, textprops={'fontsize': 10, 'fontweight': 'bold'})
    ax4.set_title('Winner Distribution', fontsize=12, fontweight='bold')

# Subplot 5: Rotation Count
ax5 = fig.add_subplot(gs[2, 1])
ax5.bar(['Rotations'], [rotations], color='#e74c3c', edgecolor='black', width=0.4)
ax5.set_ylabel('Count', fontweight='bold', fontsize=10)
ax5.set_title(f'Treap Rotations: {int(rotations)}', fontsize=12, fontweight='bold')
ax5.grid(axis='y', alpha=0.3)
ax5.text(0, rotations, f'{int(rotations)}', ha='center', va='bottom', fontweight='bold', fontsize=10)

plt.suptitle('BST vs Treap: Comprehensive Performance Analysis', 
             fontsize=15, fontweight='bold', y=0.98)
plt.savefig(f'{output_folder}/comprehensive_dashboard.png', dpi=120, bbox_inches='tight')
print(f"✓ Saved: {output_folder}/comprehensive_dashboard.png")
plt.close()

# ============================================
# Summary Report
# ============================================
print("\n" + "="*60)
print("VISUALIZATION SUMMARY")
print("="*60)
print(f"Output Folder: {output_folder}/")
print(f"Total Operations Analyzed: {len(operations)}")
print(f"BST Height: {int(heights[0])}")
print(f"Treap Height: {int(heights[1])}")
print(f"Optimal Height: {int(optimal_height)}")
print(f"Treap Rotations: {int(rotations)}")
print(f"BST Balance Factor: {balance_factors[0]:.2f}")
print(f"Treap Balance Factor: {balance_factors[1]:.2f}")

if len(bst_times) > 0:
    bst_wins = sum(bst_times < treap_times)
    treap_wins = sum(treap_times < bst_times)
    print(f"\nWinner Count:")
    print(f"  BST: {bst_wins} operations")
    print(f"  Treap: {treap_wins} operations")

print("\n✓✓✓ All visualizations generated successfully! ✓✓✓")
print("\nGenerated files in '{}/':".format(output_folder))
print("  1. operation_time_comparison.png")
print("  2. average_time_comparison.png")
print("  3. tree_height_comparison.png")
print("  4. balance_factor_comparison.png")
print("  5. rotation_count.png")
print("  6. performance_speedup.png")
print("  7. comprehensive_dashboard.png")
print("="*60)


## **Output Structure:**
#your_project/
#├── performance_metrics.csv
#├── visualize_metrics.py
#└── performance_graphs/      
#    ├── operation_time_comparison.png
#    ├── average_time_comparison.png
#    ├── tree_height_comparison.png
#    ├── balance_factor_comparison.png
#    ├── rotation_count.png
#    ├── performance_speedup.png
#    └── comprehensive_dashboard.png