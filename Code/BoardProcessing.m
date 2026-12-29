clc
clear
close all

cam_list = webcamlist
cam = webcam(cam_list{1});

img = snapshot(cam);%imread('Stickers.png');  %

color = [];
img_hsv = rgb2hsv(img);

% Define the hue ranges for orange and purple colors
orange_min = [0.05, 0.5, 0.5]; % hue, saturation, value
orange_max = [0.12, 1, 1];

purple_min = [0.3, 0.3, 0.3];
purple_max = [1, 1, 1];

% Create masks for orange and purple pieces
orange_mask = (img_hsv(:,:,1) >= orange_min(1)) & (img_hsv(:,:,1) <= orange_max(1)) & ...
              (img_hsv(:,:,2) >= orange_min(2)) & (img_hsv(:,:,2) <= orange_max(2)) & ...
              (img_hsv(:,:,3) >= orange_min(3)) & (img_hsv(:,:,3) <= orange_max(3));

purple_mask = (img_hsv(:,:,1) >= purple_min(1)) & (img_hsv(:,:,1) <= purple_max(1)) & ...
              (img_hsv(:,:,2) >= purple_min(2)) & (img_hsv(:,:,2) <= purple_max(2)) & ...
              (img_hsv(:,:,3) >= purple_min(3)) & (img_hsv(:,:,3) <= purple_max(3));

% Combine the masks for both orange and purple pieces
combined_mask = orange_mask | purple_mask;

% Perform some morphological operations to clean up the mask
cleaned_mask = imopen(combined_mask, strel('disk', 5)); % Open operation to remove small noise
cleaned_mask = imclose(cleaned_mask, strel('disk', 5)); % Close operation to fill small holes

% Label the connected components
cc = bwconncomp(cleaned_mask);

% Calculate the centroids of the detected objects
props = regionprops(cc,'all');

for i = 1:size(props, 1)
    disp(props(i).Centroid)
end

disp(processGameBoard(img, props))

% Create a UI figure for visualization
figure('Name', 'Checkerboard Detection', 'NumberTitle', 'off');
imshow(img);
title('Checkerboard Detection');

function boardMatrix = processGameBoard(image, props)
    % Parameters
    boardWidthInches = 14;
    boardHeightInches = 12;
    squareSizeInches = 2;
    coinDiameterInches = 1.5;
    boardRows = 6;
    boardCols = 7;

    % Initialize board matrix
    boardMatrix = zeros(boardRows, boardCols);

    % Detect the checkerboard in the image
    [imagePoints, boardSize] = detectCheckerboardPoints(image);

    if isempty(imagePoints) || boardSize(1) ~= boardRows || boardSize(2) ~= boardCols
        error('Checkerboard could not be detected correctly.');
    end

    % Map pixel coordinates to board space
    % Generate world points assuming a flat checkerboard in inches
    worldPoints = generateCheckerboardPoints(boardSize, squareSizeInches);

    % Estimate the transformation from world to image coordinates
    tform = estimateGeometricTransform2D(worldPoints, imagePoints, 'projective');

    

    % Transform centroids to board space
    color = zeros(size(props, 1),3);

    % Loop through centroids and assign to the board matrix
    for i = 1:size(props, 1)
        % Transform centroids to board space
        centroid = transformPointsInverse(tform, props(i).Centroid);

        % Extract board-space coordinates
        x = centroid(1);
        y = centroid(2);

        % Check if within board bounds
        if x < -2 || x > (boardWidthInches+2) || y < -2 || y > (boardHeightInches+2)
            continue; % Skip points outside the board
        end

        % Calculate row and column
        col = floor(x / squareSizeInches)+2;
        row = floor(y / squareSizeInches)+2;

        % Check if a coin is already placed in the square
        if boardMatrix(row, col) ~= 0
            continue; % Skip if square already occupied
        end

        % Extract color information (mean color within the region)
        redChannel = mean(image(props(i).PixelIdxList + 0));  % Red channel
        greenChannel = mean(image(props(i).PixelIdxList + numel(image(:,:,1))));  % Green channel
        blueChannel = mean(image(props(i).PixelIdxList + 2 * numel(image(:,:,1))));  % Blue channel
        color(i, :) = [redChannel, greenChannel, blueChannel];
        disp(color(i, :))
        if color(i,1)>200
            boardMatrix(row, col) = 1;
        else
            boardMatrix(row, col) = -1;
        end
    end
end
