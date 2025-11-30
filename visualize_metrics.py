import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
from PIL import Image
import math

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

# Set style
plt.style.use('seaborn-v0_8-darkgrid')
colors = ['#3498db', '#e74c3c']  # Blue for BST, Red for Treap

# Set matplotlib backend
import matplotlib
matplotlib.use('Agg')

# Track generated files
generated_files = []

# ============================================
# Extract common data ONCE at the beginning
# ============================================
height_row = df[df['Metric'] == 'Tree Height']
optimal_row = df[df['Metric'] == 'Optimal Height']
balance_row = df[df['Metric'] == 'Balance Factor']
rotation_row = df[df['Metric'] == 'Number of Rotations']

# Store values for reuse
heights_data = None
optimal_height_data = None
balance_factors_data = None
rotations_data = None
tree_values = None  # For dashboard reuse

if not height_row.empty:
    heights_data = height_row[['BST', 'Treap']].values[0]

if not optimal_row.empty:
    optimal_height_data = optimal_row['BST'].values[0]

if not balance_row.empty:
    balance_factors_data = balance_row[['BST', 'Treap']].values[0]

if not rotation_row.empty:
    rotations_data = rotation_row['Treap'].values[0]

# Create tree_values if we have the data
if heights_data is not None and optimal_height_data is not None:
    tree_values = [int(heights_data[0]), int(heights_data[1]), int(optimal_height_data)]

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

if len(operations) > 0:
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
    filename = f'{output_folder}/operation_time_comparison.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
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

if len(avg_operations) > 0:
    x = np.arange(len(avg_operations))
    width = 0.35
    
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
                        f'{height:.6f}',
                        ha='center', va='bottom', fontsize=8, fontweight='bold')

    plt.subplots_adjust(left=0.1, right=0.95, top=0.92, bottom=0.15)
    filename = f'{output_folder}/average_time_comparison.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
    plt.close()

# ============================================
# Figure 3: Tree Height Comparison (Line Chart with Markers)
# ============================================
if tree_values is not None:
    fig, ax = plt.subplots(figsize=(10, 6))

    categories = ['BST', 'Treap', 'Optimal']
    colors_height = ['#3498db', '#e74c3c', '#2ecc71']

    # Use both bar and line plot
    bars = ax.bar(categories, tree_values, color=colors_height, edgecolor='black', linewidth=2, width=0.6, alpha=0.7)
    ax.plot(categories, tree_values, 'o-', color='black', linewidth=2, markersize=10, label='Height Trend')

    ax.set_ylabel('Height', fontsize=13, fontweight='bold')
    ax.set_title('Tree Height Comparison', fontsize=15, fontweight='bold', pad=20)
    ax.grid(axis='y', alpha=0.3, linestyle='--')
    ax.legend(fontsize=10)

    for bar, val in zip(bars, tree_values):
        height = bar.get_height()
        ax.text(bar.get_x() + bar.get_width()/2., height,
                f'{int(val)}',
                ha='center', va='bottom', fontsize=13, fontweight='bold')

    plt.subplots_adjust(left=0.12, right=0.95, top=0.92, bottom=0.1)
    filename = f'{output_folder}/tree_height_comparison.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
    plt.close()

# ============================================
# Figure 4: Balance Factor Comparison (Horizontal Bar)
# ============================================
if balance_factors_data is not None:
    fig, ax = plt.subplots(figsize=(10, 6))

    categories = ['BST', 'Treap']
    
    # Horizontal bar chart for better readability
    bars = ax.barh(categories, balance_factors_data, color=colors, edgecolor='black', linewidth=2, height=0.5)
    ax.axvline(x=1.0, color='green', linestyle='--', linewidth=2.5, label='Perfect Balance', zorder=0)

    ax.set_xlabel('Balance Factor (Height / Optimal)', fontsize=13, fontweight='bold')
    ax.set_title('Tree Balance Factor Comparison\n(Lower is Better, 1.0 is Perfect)', fontsize=15, fontweight='bold', pad=20)
    ax.grid(axis='x', alpha=0.3, linestyle='--')
    ax.legend(fontsize=11)

    for bar, val in zip(bars, balance_factors_data):
        width = bar.get_width()
        ax.text(width, bar.get_y() + bar.get_height()/2.,
                f' {val:.2f}',
                ha='left', va='center', fontsize=13, fontweight='bold')

    plt.subplots_adjust(left=0.15, right=0.95, top=0.88, bottom=0.1)
    filename = f'{output_folder}/balance_factor_comparison.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
    plt.close()

# ============================================
# Figure 5: Rotation Count (Donut Chart)
# ============================================
if rotations_data is not None:
    fig, ax = plt.subplots(figsize=(8, 8))

    # Create a donut chart
    sizes = [rotations_data, max(rotations_data * 0.3, 100)]  # Rotations vs reference
    labels = [f'Rotations\n{int(rotations_data)}', 'Reference']
    colors_donut = ['#e74c3c', '#ecf0f1']
    explode = (0.1, 0)

    wedges, texts, autotexts = ax.pie(sizes, explode=explode, labels=labels, colors=colors_donut,
                                        autopct='%1.1f%%', startangle=90,
                                        textprops={'fontsize': 12, 'fontweight': 'bold'},
                                        wedgeprops=dict(width=0.5, edgecolor='black', linewidth=2))

    ax.set_title(f'Treap Rotation Count: {int(rotations_data)}', fontsize=15, fontweight='bold', pad=20)

    plt.subplots_adjust(left=0.1, right=0.95, top=0.92, bottom=0.1)
    filename = f'{output_folder}/rotation_count.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
    plt.close()

# ============================================
# Figure 6: Performance Speedup Analysis
# ============================================
if len(bst_times) > 0 and len(treap_times) > 0:
    fig, ax = plt.subplots(figsize=(11, 7))

    # Avoid division by zero
    speedups = np.where(treap_times > 1e-10, bst_times / treap_times, 0)

    colors_speedup = ['green' if s > 1 else 'red' if s > 0 else 'gray' for s in speedups]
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
        elif speedup > 0 and speedup < 1:
            label = f'BST {1/speedup:.1f}x faster'
            color = 'red'
        else:
            label = 'N/A'
            color = 'gray'
        ax.text(max(speedup, 0.01), i, f'  {label}', va='center', fontsize=9, color=color, fontweight='bold')

    plt.subplots_adjust(left=0.25, right=0.95, top=0.90, bottom=0.1)
    filename = f'{output_folder}/performance_speedup.png'
    plt.savefig(filename, dpi=150, bbox_inches='tight')
    generated_files.append(filename)
    print(f"✓ Saved: {filename}")
    plt.close()

# ============================================
# Figure 7: Comprehensive Dashboard
# ============================================
fig = plt.figure(figsize=(14, 10))
gs = fig.add_gridspec(3, 2, hspace=0.4, wspace=0.35)

# Subplot 1: Total Operation Times
ax1 = fig.add_subplot(gs[0, :])
if len(operations) > 0:
    x_pos = np.arange(len(operations))
    width = 0.35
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
if tree_values is not None:
    ax2.bar(['BST', 'Treap', 'Optimal'], tree_values, 
            color=['#3498db', '#e74c3c', '#2ecc71'], edgecolor='black')
    ax2.set_ylabel('Height', fontweight='bold', fontsize=10)
    ax2.set_title('Tree Height Comparison', fontsize=12, fontweight='bold')
    ax2.grid(axis='y', alpha=0.3)
    for i, v in enumerate(tree_values):
        ax2.text(i, v, str(v), ha='center', va='bottom', fontweight='bold', fontsize=9)

# Subplot 3: Balance Factors
ax3 = fig.add_subplot(gs[1, 1])
if balance_factors_data is not None:
    ax3.bar(['BST', 'Treap'], balance_factors_data, color=colors, edgecolor='black')
    ax3.axhline(y=1.0, color='green', linestyle='--', linewidth=2, label='Perfect')
    ax3.set_ylabel('Balance Factor', fontweight='bold', fontsize=10)
    ax3.set_title('Balance Factor', fontsize=12, fontweight='bold')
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
if rotations_data is not None:
    ax5.bar(['Rotations'], [rotations_data], color='#e74c3c', edgecolor='black', width=0.4)
    ax5.set_ylabel('Count', fontweight='bold', fontsize=10)
    ax5.set_title(f'Treap Rotations: {int(rotations_data)}', fontsize=12, fontweight='bold')
    ax5.grid(axis='y', alpha=0.3)
    ax5.text(0, rotations_data, f'{int(rotations_data)}', ha='center', va='bottom', fontweight='bold', fontsize=10)

plt.suptitle('BST vs Treap: Comprehensive Performance Analysis', 
             fontsize=15, fontweight='bold', y=0.98)
filename = f'{output_folder}/comprehensive_dashboard.png'
plt.savefig(filename, dpi=120, bbox_inches='tight')
generated_files.append(filename)
print(f"✓ Saved: {filename}")
plt.close()

# ============================================
# Summary Report
# ============================================
print("\n" + "="*60)
print("VISUALIZATION SUMMARY")
print("="*60)
print(f"Output Folder: {output_folder}/")
print(f"Total Operations Analyzed: {len(operations)}")

if heights_data is not None:
    print(f"BST Height: {int(heights_data[0])}")
    print(f"Treap Height: {int(heights_data[1])}")

if optimal_height_data is not None:
    print(f"Optimal Height: {int(optimal_height_data)}")

if rotations_data is not None:
    print(f"Treap Rotations: {int(rotations_data)}")

if balance_factors_data is not None:
    print(f"BST Balance Factor: {balance_factors_data[0]:.2f}")
    print(f"Treap Balance Factor: {balance_factors_data[1]:.2f}")

if len(bst_times) > 0:
    bst_wins = sum(bst_times < treap_times)
    treap_wins = sum(treap_times < bst_times)
    print(f"\nWinner Count:")
    print(f"  BST: {bst_wins} operations")
    print(f"  Treap: {treap_wins} operations")

print("\n✓✓✓ All visualizations generated successfully! ✓✓✓")
print(f"\nGenerated {len(generated_files)} files in '{output_folder}/':")
for i, f in enumerate(generated_files, 1):
    print(f"  {i}. {os.path.basename(f)}")
print("="*60)

# ============================================
# CREATE COMBINED GRID IMAGE
# ============================================
print("\n📊 Creating combined grid visualization...")

try:
    # Select specific graphs for the combined view (excluding total operations and comprehensive dashboard)
    selected_graphs = []
    
    # First, create a winner distribution pie chart separately
    winner_pie_filename = f'{output_folder}/winner_distribution.png'
    
    if len(bst_times) > 0:
        fig, ax = plt.subplots(figsize=(8, 8))
        wins = [sum(bst_times < treap_times), sum(treap_times < bst_times)]
        labels = [f'BST Wins\n({wins[0]} ops)', f'Treap Wins\n({wins[1]} ops)']
        colors_pie = ['#3498db', '#e74c3c']
        
        wedges, texts, autotexts = ax.pie(wins, labels=labels, colors=colors_pie, 
                                           autopct='%1.0f%%', startangle=90,
                                           textprops={'fontsize': 14, 'fontweight': 'bold'},
                                           explode=(0.05, 0.05))
        
        ax.set_title('Operation Winner Distribution', fontsize=16, fontweight='bold', pad=20)
        
        plt.savefig(winner_pie_filename, dpi=150, bbox_inches='tight', facecolor='white')
        print(f"✓ Created winner distribution chart: {winner_pie_filename}")
        plt.close()
    
    # Define the graphs to include in combined view
    graph_order = [
        'winner_distribution.png',           # Position 1 (top-left)
        'average_time_comparison.png',       # Position 2 (top-center)
        'tree_height_comparison.png',        # Position 3 (top-right)
        'balance_factor_comparison.png',     # Position 4 (bottom-left)
        'rotation_count.png',                # Position 5 (bottom-center)
        'performance_speedup.png'            # Position 6 (bottom-right)
    ]
    
    # Build list of images to combine
    for graph_name in graph_order:
        graph_path = f'{output_folder}/{graph_name}'
        if os.path.exists(graph_path):
            selected_graphs.append(graph_path)
    
    num_images = len(selected_graphs)
    
    if num_images > 0:
        # Create a 3x2 grid layout
        cols = 3
        rows = 2
        
        fig = plt.figure(figsize=(21, 13))
        gs = fig.add_gridspec(rows, cols, hspace=0.25, wspace=0.25)
        
        for idx, img_path in enumerate(selected_graphs):
            if idx >= rows * cols:  # Safety check
                break
                
            try:
                img = Image.open(img_path)
                
                # Calculate subplot position
                row = idx // cols
                col = idx % cols
                ax = fig.add_subplot(gs[row, col])
                
                ax.imshow(img)
                ax.axis('off')
                
                # Add title with clean formatting
                title = os.path.basename(img_path).replace('.png', '').replace('_', ' ').title()
                ax.set_title(title, fontsize=12, fontweight='bold', pad=10)
                
            except Exception as e:
                print(f"⚠️  Could not load {img_path}: {e}")
        
        # Add overall title
        plt.suptitle('BST vs Treap: Complete Performance Analysis Dashboard', 
                     fontsize=19, fontweight='bold', y=0.98)
        
        # Save combined image
        combined_filename = f'{output_folder}/ALL_GRAPHS_COMBINED.png'
        plt.savefig(combined_filename, dpi=150, bbox_inches='tight', facecolor='white')
        print(f"✓ Saved combined grid: {combined_filename}")
        plt.close()
        
        # Add winner distribution to generated files if not already there
        if winner_pie_filename not in generated_files:
            generated_files.append(winner_pie_filename)
        
        # Add combined to generated files
        if combined_filename not in generated_files:
            generated_files.append(combined_filename)
        
    else:
        print("⚠️  No images to combine")
        
except Exception as e:
    print(f"⚠️  Could not create combined grid: {e}")

# ============================================
# DISPLAY THE COMBINED IMAGE
# ============================================
print("\n🖼️  Opening combined visualization...")

try:
    combined_img_path = f'{output_folder}/ALL_GRAPHS_COMBINED.png'
    
    if os.path.exists(combined_img_path):
        # Open and display the combined image
        combined_img = Image.open(combined_img_path)
        combined_img.show()
        
        print("✓ Combined visualization displayed!")
        print(f"\n💾 You can find the combined image at: {combined_img_path}")
        
    else:
        print("⚠️  Combined image file not found")
        
except Exception as e:
    print(f"⚠️  Could not display combined image: {e}")
    print("\nFallback: Opening images individually...")
    
    # Fallback: open images individually
    for img_path in generated_files:
        try:
            img = Image.open(img_path)
            img.show()
        except Exception as e:
            print(f"⚠️  Could not open {img_path}: {e}")

# ============================================
# FINAL SUMMARY WITH FILE LOCATIONS
# ============================================
print("\n" + "="*70)
print("📁 ALL GENERATED FILES")
print("="*70)
print(f"\n📂 Location: {os.path.abspath(output_folder)}/\n")

individual_files = [f for f in generated_files if 'ALL_GRAPHS_COMBINED' not in f]
combined_files = [f for f in generated_files if 'ALL_GRAPHS_COMBINED' in f]

print("Individual Graphs:")
for i, f in enumerate(individual_files, 1):
    print(f"  {i}. {os.path.basename(f)}")

if combined_files:
    print(f"\n⭐ Combined Visualization:")
    for f in combined_files:
        print(f"  • {os.path.basename(f)}")

print("\n" + "="*70)
print("✅ All visualizations completed successfully!")
print("="*70)


## **Output:**
#┌──────────────────────┬──────────────────────┬──────────────────────┐
#│ Winner Distribution  │  Average Times       │  Tree Height         │
#├──────────────────────┼──────────────────────┼──────────────────────┤
#│ Balance Factor       │  Rotation Count      │  Performance Speedup │
#└──────────────────────┴──────────────────────┴──────────────────────┘

## **Updated File Structure:**
#performance_graphs/
#├── operation_time_comparison.png          ← Individual (not in combined)
#├── average_time_comparison.png            ← Individual + Combined
#├── tree_height_comparison.png             ← Individual + Combined
#├── balance_factor_comparison.png          ← Individual + Combined
#├── rotation_count.png                     ← Individual + Combined
#├── performance_speedup.png                ← Individual + Combined
#├── winner_distribution.png                ← NEW! Individual + Combined
#├── comprehensive_dashboard.png            ← Individual (not in combined)
#└── ALL_GRAPHS_COMBINED.png                ← ⭐ COMBINED (6 graphs)