import os

def collect_header_files(output_file):
    # 获取当前目录
    current_directory = os.getcwd()

    # 创建或打开 output.txt 文件以写入
    with open(output_file, 'w') as outfile:
        # 遍历当前目录中的所有文件
        for filename in os.listdir(current_directory):
            # 检查文件是否为 .h 文件
            if filename.endswith('.h'):
                # 获取完整的文件路径
                file_path = os.path.join(current_directory, filename)
                
                # 打开并读取 .h 文件
                with open(file_path, 'r') as infile:
                    content = infile.read()
                    
                    # 将文件内容写入 output.txt
                    outfile.write(f'Contents of {filename}:\n')
                    outfile.write(content)
                    outfile.write('\n')  # 添加换行，分隔文件内容

if __name__ == '__main__':
    collect_header_files('sum_head_file.txt')
    print("Header file contents have been written to output.txt")