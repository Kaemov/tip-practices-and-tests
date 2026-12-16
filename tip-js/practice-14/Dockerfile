FROM node:24-alpine
WORKDIR /app
COPY practice-13/package.json practice-13/
RUN npm install --prefix practice-13 --omit=dev
COPY practice-13/ practice-13/
COPY practice-14/ practice-14/
USER node
EXPOSE 5505
CMD ["node", "practice-14/start.js"]
