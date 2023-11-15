f = fopen('C:\Users\aleks\Desktop\15.11.2023\software\Image_Negative_App\lena128_neg.bin', 'rb');
figure; imshow(uint8(reshape(fread(f), [128, 128])'));
fclose(f);